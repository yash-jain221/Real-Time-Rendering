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

	GLFWwindow* window = glfwCreateWindow(width, height, "Normal Mapping Assignment", NULL, NULL);

	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);
	gladLoadGL();

	// Parameters for normal mapping
	bool enableNormalMapping = true;
	bool enableSpecular = true;
	float bumpScale = 1.0f;
	float lightIntensity = 1.0f;
	glm::vec3 lightColor = glm::vec3(1.0f, 1.0f, 1.0f);
	glm::vec3 lightPos = glm::vec3(50.0f, 50.0f, 50.0f);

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
	Shader normalMapShader("model.vert", "normal.frag");

	Model sphere = Model("r_normal_cube/r_normal_cube_reversed_x.obj");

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

	float rotation = 0.0f;

	/*Texture diffuseTexture("wood_box/textures/chest_basecolor.png", "diffuse", 0, GL_RGBA, GL_UNSIGNED_BYTE);
	Texture normalTexture("wood_box/textures/Chest normal.png", "normal", 1, GL_RGBA, GL_UNSIGNED_BYTE);

	std::cout << "Diffuse texture loaded: " << diffuseTexture.path
		<< " | ID: " << diffuseTexture.ID << std::endl;
	std::cout << "Normal texture loaded: " << normalTexture.path
		<< " | ID: " << normalTexture.ID << std::endl;*/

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

		ImGui::Begin("Normal Mapping Controls");
		ImGui::Text("Normal Mapping Settings");
		ImGui::Separator();
		ImGui::Checkbox("Enable Normal Mapping", &enableNormalMapping);
		ImGui::Checkbox("Enable Specular", &enableSpecular);
		ImGui::SliderFloat("Bump Scale", &bumpScale, 0.0f, 2.0f);
		ImGui::SliderFloat("Light Intensity", &lightIntensity, 0.0f, 3.0f);

		ImGui::Spacing();
		ImGui::Text("Light Properties");
		ImGui::Separator();
		ImGui::ColorEdit3("Light Color", &lightColor.x);
		ImGui::SliderFloat3("Light Position", &lightPos.x, -100.0f, 100.0f);

		ImGui::End();

		auto setShaderUniforms = [&](Shader& shader, glm::mat4 model) {
			shader.Activate();
			/*glActiveTexture(GL_TEXTURE0);
			diffuseTexture.Bind();

			glActiveTexture(GL_TEXTURE1);
			normalTexture.Bind();*/

			// Set uniforms
			glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
			/*glUniform1i(glGetUniformLocation(shader.ID, "diffuseMap"), 0);
			glUniform1i(glGetUniformLocation(shader.ID, "normalMap"), 1);*/
			glUniform1i(glGetUniformLocation(shader.ID, "enableNormalMapping"), enableNormalMapping);
			glUniform1i(glGetUniformLocation(shader.ID, "enableSpecular"), enableSpecular);
			glUniform1f(glGetUniformLocation(shader.ID, "bumpScale"), bumpScale);
			glUniform1f(glGetUniformLocation(shader.ID, "lightIntensity"), lightIntensity);
			glUniform3fv(glGetUniformLocation(shader.ID, "lightColor"), 1, &lightColor.x);
			glUniform3fv(glGetUniformLocation(shader.ID, "lightPos"), 1, &lightPos.x);
			
		};

		float time = glfwGetTime();
		float angle = time * glm::radians(50.0f);

		// Draw rotating sphere
		glm::mat4 sphereModel = glm::mat4(1.0);
		glm::mat4 sphereRotate = glm::rotate(glm::mat4(1.0), angle, glm::vec3(0, 1, 0));
		glm::mat4 sphereScale = glm::scale(glm::mat4(1.0), glm::vec3(1, 1, 1));
		glm::mat4 sphereTranslate = glm::translate(glm::mat4(1.0), glm::vec3(0.0f, 0.0f, 0.0f));
		sphereModel = sphereTranslate * sphereScale * sphereRotate;
		setShaderUniforms(normalMapShader, sphereModel);
		sphere.Draw(normalMapShader, camera);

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
	normalMapShader.Delete();
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}
