#include"Model.h"
#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_glfw.h"
#include "imgui/backends/imgui_impl_opengl3.h"

const unsigned int width = 1800;
const unsigned int height = 1800;

static int selected_mode = 0;
float scaleNumTiles = 100.0f;

int main()
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(width, height, "MipMapping Assignment", NULL, NULL);

	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);
	gladLoadGL();

	
	static char texturePath[256] = "DefaultMaterial_baseColor.jpg";
	bool useCustomTexture = false;
	static int textureTypeSelection = 0;
	const char* textureTypes[] = { "diffuse", "specular", "normal" };

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;

	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");

	ImGui::StyleColorsDark();

	glViewport(0, 0, 1600, 1600);

	Shader defaultShader("default.vert", "default.frag");

	Model plane1 = Model("checkered_tiles/checkered_tiles.obj", 0);
	Model plane2 = Model("checkered_tiles/checkered_tiles.obj", 1);
	Model plane3 = Model("checkered_tiles/checkered_tiles.obj", 2);
	Model plane4 = Model("checkered_tiles/checkered_tiles.obj", 3);
	Model plane5 = Model("checkered_tiles/checkered_tiles.obj", 4);

	Camera camera(width, height, glm::vec3(0.0f, 100.0f, 1000.0f));

	float rotation = 0.0f;

	while (!glfwWindowShouldClose(window))
	{
		glEnable(GL_DEPTH_TEST);
		glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		ImGuiIO& io = ImGui::GetIO(); (void)io;
		camera.updateMatrix(45.0f, 0.1f, 100000.0f);
		camera.Inputs(window, io);

		ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_Always);
		ImGui::SetNextWindowSize(ImVec2(380, 0), ImGuiCond_Once);

		ImGui::Begin("Mip Map Controls");
		ImGui::RadioButton("No Mipmaps (GL_LINEAR)", &selected_mode, 0);
		ImGui::RadioButton("Nearest Mipmap (GL_NEAREST_MIPMAP_NEAREST)", &selected_mode, 1);
		ImGui::RadioButton("Bilinear (GL_LINEAR_MIPMAP_NEAREST)", &selected_mode, 2);
		ImGui::RadioButton("Trilinear (GL_LINEAR_MIPMAP_LINEAR)", &selected_mode, 3);
		ImGui::RadioButton("Nearest Linear Mipmap (GL_NEAREST_MIPMAP_LINEAR)", &selected_mode, 4);
		ImGui::Spacing();
		ImGui::SliderFloat("Scale Number of Tiles", &scaleNumTiles, 1.0f, 1000.0f);
		ImGui::End();

		ImGui::SetNextWindowPos(ImVec2(10, 200), ImGuiCond_FirstUseEver);
		ImGui::SetNextWindowSize(ImVec2(400, 200), ImGuiCond_FirstUseEver);
		ImGui::Begin("Texture Swapper");

		ImGui::Text("Custom Texture Controls");
		ImGui::Separator();

		ImGui::Combo("Texture Type", &textureTypeSelection, textureTypes, IM_ARRAYSIZE(textureTypes));

		// Texture path input
		ImGui::InputText("Texture Path", texturePath, IM_ARRAYSIZE(texturePath));
		ImGui::SameLine();

		ImGui::Spacing();

		// Apply button
		if (ImGui::Button("Apply Custom Texture", ImVec2(180, 30))) {
			plane1.ReplaceTexture(texturePath, textureTypes[textureTypeSelection], 0);
			plane2.ReplaceTexture(texturePath, textureTypes[textureTypeSelection], 1);
			plane3.ReplaceTexture(texturePath, textureTypes[textureTypeSelection], 2);
			plane4.ReplaceTexture(texturePath, textureTypes[textureTypeSelection], 3);
			plane5.ReplaceTexture(texturePath, textureTypes[textureTypeSelection], 4);
			useCustomTexture = true;
		}

		ImGui::SameLine();

		// Restore button
		if (ImGui::Button("Restore Original", ImVec2(180, 30))) {
			plane1.RestoreOriginalTextures();
			plane2.RestoreOriginalTextures();
			plane3.RestoreOriginalTextures();
			plane4.RestoreOriginalTextures();
			plane5.RestoreOriginalTextures();
			useCustomTexture = false;
		}

		ImGui::Spacing();
		ImGui::Text("Status: %s", useCustomTexture ? "Using Custom Texture" : "Using MTL Textures");

		ImGui::End();

		auto setShaderUniforms = [&](Shader& shader, glm::mat4 model) {
			shader.Activate();
	
			glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
			glUniform1f(glGetUniformLocation(shader.ID, "scaleNumTiles"), scaleNumTiles);
		};

		float time = glfwGetTime();
		float angle = time * glm::radians(10.0f);

		glm::mat4 planeModel = glm::mat4(1.0);
		glm::mat4 planeScale = glm::scale(glm::mat4(1.0), glm::vec3(500, 1, 500));
		glm::mat4 planeTranslate = glm::translate(glm::mat4(1.0), glm::vec3(0.0f, 0.0f, 0.0f));
		glm::mat4 planeRotate = glm::rotate(glm::mat4(1.0), angle, glm::vec3(0, 1, 0));

		planeModel = planeTranslate * planeScale * planeRotate;
		setShaderUniforms(defaultShader, planeModel);

		if (selected_mode == 0) {
			plane1.Draw(defaultShader, camera);
		}
		if (selected_mode == 1) {
			plane2.Draw(defaultShader, camera);
		}
		if (selected_mode == 2) {
			plane3.Draw(defaultShader, camera);
		}
		if (selected_mode == 3) {
			plane4.Draw(defaultShader, camera);
		}
		if (selected_mode == 4) {
			plane5.Draw(defaultShader, camera);
		}

		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
	defaultShader.Delete();
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}
