

#include"Model.h"
#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_glfw.h"
#include "imgui/backends/imgui_impl_opengl3.h"

const unsigned int width = 1800;
const unsigned int height = 1800;


int main()
{

	glfwInit();

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(width, height, "Reflectance Assignment", NULL, NULL);

	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);

	gladLoadGL();

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;

	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");

	ImGui::StyleColorsDark();
	glViewport(0, 0, 1600, 1600);

	glm::vec3 pos1(-10.0f, 0.0f, 0.0f);  // left
	glm::vec3 pos2(0.0f, 0.0f, 0.0f);  // center
	glm::vec3 pos3(10.0f, 0.0f, 0.0f);  // right

	Shader phongShader("teapot.vert", "phong.frag");
	Shader goochShader("teapot.vert", "gooch.frag");
	Shader onShader("teapot.vert", "oren_nayar.frag");

	Camera camera(width, height, glm::vec3(0.0f, 5.0f, 35.0f));
	Model teapot = Model("utah_teapot.obj");
	Model light = Model("source/model.obj");


	glm::vec3 lightPos(20.0f, 5.0f, 10.0f);
	glm::vec4 lightColor(1.0f);

	// Phong
	float phongShininess = 32.0f;
	float phongSpecular = 0.5f;

	// Oren-Nayar
	float orenSigma = 0.5f;
	float orenAmbient = 0.1f;

	// Gooch
	glm::vec3 coolColor(0.0f, 0.2f, 0.6f);
	glm::vec3 warmColor(0.9f, 0.6f, 0.2f);
	float kCool = 0.85f;
	float kWarm = 0.55f;

	glEnable(GL_DEPTH_TEST);

	while (!glfwWindowShouldClose(window))
	{
		glEnable(GL_DEPTH_TEST);
		//glBindFramebuffer(GL_FRAMEBUFFER, FBO);
		glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		ImGuiIO& io = ImGui::GetIO();

		ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_Always);
		ImGui::SetNextWindowSize(ImVec2(320, 0), ImGuiCond_Once);
		ImGui::Begin("Lighting Controls");

		camera.Inputs(window, io);
		camera.updateMatrix(45.0f, 0.1f, 10000.0f);

		float time = glfwGetTime();
		float angle = time * glm::radians(50.0f); // 30 deg/sec


		// Phong
		ImGui::Text("Phong");
		ImGui::InputFloat("Shininess", &phongShininess, 1.0f, 256.0f);
		ImGui::InputFloat("Specular Strength", &phongSpecular, 0.0f, 1.0f);

		// Oren–Nayar
		ImGui::Separator();
		ImGui::Text("Oren-Nayar");
		ImGui::InputFloat("Sigma", &orenSigma, 0.0f, 1.5f);
		ImGui::InputFloat("Ambient", &orenAmbient, 0.0f, 0.3f);

		// Gooch
		ImGui::Separator();
		ImGui::Text("Gooch");
		ImGui::ColorEdit3("Cool Color", &coolColor.x);
		ImGui::ColorEdit3("Warm Color", &warmColor.x);
		ImGui::InputFloat("kCool", &kCool, 0.0f, 1.0f);
		ImGui::InputFloat("kWarm", &kWarm, 0.0f, 1.0f);

		// Light
		ImGui::Separator();
		ImGui::Text("Light Position");
		ImGui::InputFloat3("Light Pos", &lightPos.x);

		ImGui::End();

		phongShader.Activate();
		glm::mat4 teapotTranslate1 = glm::translate(glm::mat4(1.0f), pos1);
		glm::mat4 teapotRotate = glm::rotate(glm::mat4(1.0f), angle, glm::vec3(0, 1, 0));
		glm::mat4 teapotModel1 = teapotTranslate1 * teapotRotate;
		glUniformMatrix4fv(glGetUniformLocation(phongShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(teapotModel1));
		glUniform4f(glGetUniformLocation(phongShader.ID, "lightColor"), lightColor.x, lightColor.y, lightColor.z, lightColor.w);
		glUniform1f(glGetUniformLocation(phongShader.ID, "shininess"), phongShininess);
		glUniform1f(glGetUniformLocation(phongShader.ID, "specStrength"), phongSpecular);
		glUniform3fv(glGetUniformLocation(phongShader.ID, "lightPos"), 1, &lightPos.x);

		goochShader.Activate();
		glm::mat4 teapotTranslate2 = glm::translate(glm::mat4(1.0f), pos2);
		glm::mat4 teapotModel2 = teapotTranslate2 * teapotRotate;
	/*	glm::vec3 cool = coolColor / 255.0f;
		glm::vec3 warm = warmColor / 255.0f;*/
		glUniformMatrix4fv(glGetUniformLocation(goochShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(teapotModel2));
		glUniform4f(glGetUniformLocation(goochShader.ID, "lightColor"), lightColor.x, lightColor.y, lightColor.z, lightColor.w);
		glUniform3f(glGetUniformLocation(goochShader.ID, "coolColor"), coolColor.x, coolColor.y, coolColor.z);
		glUniform3f(glGetUniformLocation(goochShader.ID, "warmColor"), warmColor.x, warmColor.y, warmColor.z);
		glUniform1f(glGetUniformLocation(goochShader.ID, "kCool"), kCool);
		glUniform1f(glGetUniformLocation(goochShader.ID, "kWarm"), kWarm);
		glUniform3fv(glGetUniformLocation(goochShader.ID, "lightPos"), 1, &lightPos.x);


		onShader.Activate();
		glm::mat4 teapotTranslate3 = glm::translate(glm::mat4(1.0f), pos3);
		glm::mat4 teapotModel3 = teapotTranslate3 * teapotRotate;
		glUniformMatrix4fv(glGetUniformLocation(onShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(teapotModel3));
		glUniform4f(glGetUniformLocation(onShader.ID, "lightColor"), lightColor.x, lightColor.y, lightColor.z, lightColor.w);
		glUniform1f(glGetUniformLocation(onShader.ID, "sigma"), orenSigma);
		glUniform1f(glGetUniformLocation(onShader.ID, "ambientStrength"), orenAmbient);
		glUniform3fv(glGetUniformLocation(onShader.ID, "lightPos"), 1, &lightPos.x);

		teapot.Draw(phongShader, camera);
		teapot.Draw(goochShader, camera);
		teapot.Draw(onShader, camera);

		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	phongShader.Delete();
	goochShader.Delete();
	onShader.Delete();

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}