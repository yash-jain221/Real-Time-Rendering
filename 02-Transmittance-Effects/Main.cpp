#include"Model.h"
#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_glfw.h"
#include "imgui/backends/imgui_impl_opengl3.h"

const unsigned int width = 1800;
const unsigned int height = 1800;

unsigned int loadCubemap(std::vector<std::string> faces)
{
	unsigned int textureID;
	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

	int width, height, nrChannels;

	for (unsigned int i = 0; i < faces.size(); i++)
	{
		unsigned char* data =
			stbi_load(faces[i].c_str(), &width, &height, &nrChannels, 0);

		if (data)
		{
			GLenum format = (nrChannels == 3) ? GL_RGB : GL_RGBA;

			glTexImage2D(
				GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
				0,
				format,
				width,
				height,
				0,
				format,
				GL_UNSIGNED_BYTE,
				data
			);

			stbi_image_free(data);
		}
		else
		{
			std::cout << "Cubemap failed to load at path: "
				<< faces[i] << std::endl;
			stbi_image_free(data);
		}
	}

	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	return textureID;
}

float skyboxVertices[] = {
	-1,  1, -1,  -1, -1, -1,   1, -1, -1,
	 1, -1, -1,   1,  1, -1,  -1,  1, -1,

	-1, -1,  1,  -1, -1, -1,  -1,  1, -1,
	-1,  1, -1,  -1,  1,  1,  -1, -1,  1,

	 1, -1, -1,   1, -1,  1,   1,  1,  1,
	 1,  1,  1,   1,  1, -1,   1, -1, -1,

	-1, -1,  1,  -1,  1,  1,   1,  1,  1,
	 1,  1,  1,   1, -1,  1,  -1, -1,  1,

	-1,  1, -1,   1,  1, -1,   1,  1,  1,
	 1,  1,  1,  -1,  1,  1,  -1,  1, -1,

	-1, -1, -1,  -1, -1,  1,   1, -1,  1,
	 1, -1,  1,   1, -1, -1,  -1, -1, -1
};

int main()
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(width, height, "Transmission Assignment", NULL, NULL);

	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);
	gladLoadGL();

	// Parameters for each render mode
	int renderMode = 0;

	// Mode 1: Refraction
	float refractiveIndex = 1.0f / 1.52f;

	// Mode 2: Fresnel
	float fresnelEta = 1.0f / 1.52f;
	float fresnelF0 = 0.04f;

	// Mode 3: Chromatic Dispersion
	float etaR = 1.0f / 1.50f;
	float etaG = 1.0f / 1.52f;
	float etaB = 1.0f / 1.54f;
	float chromaticF0 = 0.04f;

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;

	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");

	ImGui::StyleColorsDark();

	glViewport(0, 0, 1600, 1600);

	std::vector<std::string> faces =
	{
		"skybox/right.jpg",
		"skybox/left.jpg",
		"skybox/top.jpg",
		"skybox/bottom.jpg",
		"skybox/front.jpg",
		"skybox/back.jpg"
	};

	Shader skyboxShader("skybox.vert", "skybox.frag");
	Shader teapotShader("model.vert", "transmission.frag");
	Shader sphereShader("model.vert", "transmission.frag");
	Shader torusShader("model.vert", "transmission.frag");

	Model sphere = Model("sphere.obj");
	Model teapot = Model("utah_teapot.obj");
	Model torus = Model("torus.obj");

	unsigned int cubemapTexture = loadCubemap(faces);

	unsigned int skyboxVAO, skyboxVBO;
	glGenVertexArrays(1, &skyboxVAO);
	glGenBuffers(1, &skyboxVBO);

	glBindVertexArray(skyboxVAO);
	glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);

	glBufferData(
		GL_ARRAY_BUFFER,
		sizeof(skyboxVertices),
		&skyboxVertices,
		GL_STATIC_DRAW
	);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(
		0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0
	);

	glBindVertexArray(0);

	Camera camera(width, height, glm::vec3(0.0f, 5.0f, 60.0f));

	while (!glfwWindowShouldClose(window))
	{
		glEnable(GL_DEPTH_TEST);
		glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		ImGuiIO& io = ImGui::GetIO(); (void)io;
		camera.Inputs(window, io);

		glDepthFunc(GL_LEQUAL);

		ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_Always);
		ImGui::SetNextWindowSize(ImVec2(380, 0), ImGuiCond_Once);

		ImGui::Begin("Material Properties");

		ImGui::Text("Render Mode");
		ImGui::Separator();
		ImGui::RadioButton("Reflection", &renderMode, 0);
		ImGui::RadioButton("Refraction", &renderMode, 1);
		ImGui::RadioButton("Fresnel", &renderMode, 2);
		ImGui::RadioButton("Chromatic Dispersion", &renderMode, 3);

		ImGui::Spacing();
		ImGui::Separator();

		if (renderMode == 1)
		{
			ImGui::Text("Refraction Parameters");
			ImGui::SliderFloat("Refractivity (eta)", &refractiveIndex, 0.1f, 1.0f, "%.3f");

			ImGui::Spacing();
			ImGui::Text("Presets:");
			if (ImGui::Button("Air (1.0)")) refractiveIndex = 1.0f;
		}
		else if (renderMode == 2)
		{
			ImGui::Text("Fresnel Parameters");
			ImGui::SliderFloat("Refractive Index (eta)", &fresnelEta, 0.0f, 1.0f, "%.3f");
			ImGui::SliderFloat("Base Reflectivity (F0)", &fresnelF0, 0.0f, 1.0f, "%.3f");

			ImGui::Spacing();
			ImGui::Text("Material Presets:");
			if (ImGui::Button("Glass (F0=0.04)")) {
				fresnelEta = 1.0f / 1.52f;
				fresnelF0 = 0.04f;
			}
		}
		else if (renderMode == 3)
		{
			ImGui::Text("Chromatic Dispersion Parameters");
			ImGui::SliderFloat("Red Channel (etaR)", &etaR, 0.0f, 1.0f, "%.4f");
			ImGui::SliderFloat("Green Channel (etaG)", &etaG, 0.0f, 1.0f, "%.4f");
			ImGui::SliderFloat("Blue Channel (etaB)", &etaB, 0.0f, 1.0f, "%.4f");
			ImGui::SliderFloat("Base Reflectivity (F0)", &chromaticF0, 0.0f, 1.0f, "%.3f");

			ImGui::Spacing();
			ImGui::Text("Dispersion Presets:");
			if (ImGui::Button("Diamond (High)")) {
				etaR = 1.0f / 2.407f;
				etaG = 1.0f / 2.417f;
				etaB = 1.0f / 2.451f;
				chromaticF0 = 0.17f;
			}
			if (ImGui::Button("Rainbow (Extreme)")) {
				etaR = 1.0f / 1.40f;
				etaG = 1.0f / 1.52f;
				etaB = 1.0f / 1.70f;
				chromaticF0 = 0.04f;
			}
		}

		ImGui::End();

		auto setShaderUniforms = [&](Shader& shader, glm::mat4 model) {
			shader.Activate();
			glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
			glUniform1i(glGetUniformLocation(shader.ID, "skybox"), 0);
			glUniform1i(glGetUniformLocation(shader.ID, "renderMode"), renderMode);

			// Mode 1: Refraction
			glUniform1f(glGetUniformLocation(shader.ID, "refractiveIndex"), refractiveIndex);

			// Mode 2: Fresnel
			glUniform1f(glGetUniformLocation(shader.ID, "fresnelEta"), fresnelEta);
			glUniform1f(glGetUniformLocation(shader.ID, "fresnelF0"), fresnelF0);

			// Mode 3: Chromatic Dispersion
			glUniform1f(glGetUniformLocation(shader.ID, "etaR"), etaR);
			glUniform1f(glGetUniformLocation(shader.ID, "etaG"), etaG);
			glUniform1f(glGetUniformLocation(shader.ID, "etaB"), etaB);
			glUniform1f(glGetUniformLocation(shader.ID, "chromaticF0"), chromaticF0);
		};

		glm::mat4 sphereModel = glm::translate(glm::mat4(1.0f), glm::vec3(27.0f, 35.0f, 0.0f)) * glm::scale(glm::mat4(1.0f), glm::vec3(3, 3, 3));
		setShaderUniforms(sphereShader, sphereModel);
		sphere.Draw(sphereShader, camera);

		// Draw teapot
		glm::mat4 teapotModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f)) * glm::scale(glm::mat4(1.0f), glm::vec3(2, 2, 2));
		setShaderUniforms(teapotShader, teapotModel);
		teapot.Draw(teapotShader, camera);

		// Draw torus
		glm::mat4 torusModel = glm::translate(glm::mat4(1.0f), glm::vec3(15.0f, 0.0f, 0.0f)) * glm::scale(glm::mat4(1.0f), glm::vec3(5, 5, 5));
		setShaderUniforms(torusShader, torusModel);
		torus.Draw(torusShader, camera);

		// Draw skybox
		skyboxShader.Activate();
		camera.updateMatrix(45.0f, 0.1f, 10000.0f);
		camera.createMatrix(skyboxShader, "camMatrix");
		glBindVertexArray(skyboxVAO);

		glm::mat4 skyboxModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f)) * glm::scale(glm::mat4(1.0f), glm::vec3(200.0f));

		glUniform1i(glGetUniformLocation(skyboxShader.ID, "skybox"), 0);
		glUniformMatrix4fv(glGetUniformLocation(skyboxShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(skyboxModel));
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
		glDrawArrays(GL_TRIANGLES, 0, 36);
		glDepthFunc(GL_LESS);

		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
	skyboxShader.Delete();
	teapotShader.Delete();
	sphereShader.Delete();
	torusShader.Delete();
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}
