#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<iostream>
#include <vector>
#include <cmath>

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}


int main() {
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(800, 600, "Practica Renm", NULL, NULL);
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}
	glViewport(0, 0, 800, 600);

	//Programa apartir de aqui
	std::vector<float> verticesEsfera;

	int diviciones = 40;
	float PI = 3.14159265358979323846f;
	float radio = 0.6f;
	int stacks = 40;

	for (int i = 0; i <= stacks; ++i) {
		float phi = PI * (float)i / stacks;
		for (int j = 0; j <= diviciones; ++j) {
			float theta = 2.0f * PI * (float)j / diviciones;

			float x = radio * sin(phi) * cos(theta);
			float y = radio * sin(phi) * sin(theta);
			float  z = radio * cos(phi);

			verticesEsfera.push_back(x);
			verticesEsfera.push_back(y);
			verticesEsfera.push_back(z);
		};
	};

	std::vector<float> verticesCilindro;
	float redcil = 0.4f;
	int segs = 30;
	for (int i = 0; i <= 10; i++) {
		float y = -0.5f + (float)i / 10.0f;
		for (int j = 0; j <= segs; j++) {
			float theta = 2.0f * PI * (float)j / segs;
			verticesCilindro.push_back(redcil * cos(theta));
			verticesCilindro.push_back(y);
			verticesCilindro.push_back(redcil * sin(theta));
		};
	};

	float verticesCubo[] = {
		-0.4f,-0.4f,-0.4f,  0.4f,-0.4f,-0.4f,  0.4f, 0.4f,-0.4f, -0.4f, 0.4f,-0.4f,
		-0.4f,-0.4f, 0.4f,  0.4f,-0.4f, 0.4f,  0.4f, 0.4f, 0.4f, -0.4f, 0.4f, 0.4f,
	};

	unsigned int cubeIndices[] = {
		0, 1, 1, 2, 2, 3, 3, 0,
		4, 5, 5, 6, 6, 7, 7, 4,
		0, 4, 1, 5, 2, 6, 3, 7
	};



	unsigned int VAOs[3];
	unsigned int VBOs[3];
	unsigned int EBO;
	glGenVertexArrays(3, VAOs);
	glGenBuffers(3, VBOs);
	//Esfera
	glBindVertexArray(VAOs[0]);

	glBindBuffer(GL_ARRAY_BUFFER, VBOs[0]);
	glBufferData(GL_ARRAY_BUFFER, verticesEsfera.size() * sizeof(float), verticesEsfera.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	//Cilindro
	glBindVertexArray(VAOs[1]);
	glBindBuffer(GL_ARRAY_BUFFER, VBOs[1]);
	glBufferData(GL_ARRAY_BUFFER, verticesCilindro.size() * sizeof(float), verticesCilindro.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	//Cubo
	glBindVertexArray(VAOs[2]);
	glBindBuffer(GL_ARRAY_BUFFER, VBOs[2]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(verticesCubo), verticesCubo, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glGenBuffers(1, &EBO);

	glBindVertexArray(VAOs[2]);
	glBindBuffer(GL_ARRAY_BUFFER, VBOs[2]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(verticesCubo), verticesCubo, GL_STATIC_DRAW);

	// Indices Cubo
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cubeIndices), cubeIndices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);


	glBindVertexArray(0);

	



	const char* vertexShaderSource = "#version 330 core\n"
		"layout (location = 0) in vec3 aPos;\n"
		"uniform mat4 model;\n"
		"uniform mat4 projection;\n"
		"void main()\n"
		"{\n"
		"   gl_Position = projection * model * vec4(aPos, 1.0);\n"
		"}\0";

	const char* fragmentShaderSource = "#version 330 core\n"
		"out vec4 FragColor;\n"
		"in vec3 ourColor;\n"
		"void main()\n"
		"{\n"
		"FragColor = vec4(1.0, 0.5, 0.2, 1.0);\n"
		"}\0";

	unsigned int vertexShader;
	vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
	glCompileShader(vertexShader);
	int success;
	char infoLog[512];
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	unsigned int fragmentShader;
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragmentShader);
	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	unsigned int shaderProgram;
	shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);
	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
	if (!success) {
		glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
	}

	bool usarprespectiva = true;

	glUseProgram(shaderProgram);

	unsigned int modelLoc = glGetUniformLocation(shaderProgram, "model");
	unsigned int projLoc = glGetUniformLocation(shaderProgram, "projection");

	glEnable(GL_DEPTH_TEST);
	glPointSize(2.0f);

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);





	while (!glfwWindowShouldClose(window))
	{
		if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
			glfwSetWindowShouldClose(window, true);
		if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS) usarprespectiva = true;
		if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS) usarprespectiva = false;

		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glUseProgram(shaderProgram);

		float proj[16] = { 0 };
		if (usarprespectiva) {
			float fov = 1.0f, f = 100.0f, n = 0.1f, aspect = 800.0f / 600.0f;
			proj[0] = 1.0f / (aspect * tan(fov / 2.0f));
			proj[5] = 1.0f / tan(fov / 2.0f);
			proj[10] = -(f + n) / (f - n);
			proj[11] = -1.0f;
			proj[14] = -(2.0f * f * n) / (f - n);
		}
		else {
			float aspect = 800.0f / 600.0f;
			proj[0] = 1.0f / aspect;
			proj[5] = 1.0f;
			proj[10] = -0.1f;
			proj[15] = 1.0f;
		}
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, proj);

		float angle = glfwGetTime();

	
		float modelEsfera[16] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };
		modelEsfera[0] = cos(angle); modelEsfera[2] = sin(angle); 
		modelEsfera[8] = -sin(angle); modelEsfera[10] = cos(angle);
		modelEsfera[12] = -1.5f;
		modelEsfera[14] = -3.5f; 
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, modelEsfera);
		glBindVertexArray(VAOs[0]);
		glDrawArrays(GL_POINTS, 0, verticesEsfera.size() / 3);


		float modelCubo[16] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };
		modelCubo[0] = cos(angle); modelCubo[2] = sin(angle);
		modelCubo[8] = -sin(angle); modelCubo[10] = cos(angle); 
		modelCubo[12] = 0.0f; modelCubo[14] = -3.5f;
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, modelCubo);
		glBindVertexArray(VAOs[2]);
		glDrawElements(GL_LINES, 24, GL_UNSIGNED_INT, 0);


		float modelCil[16] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };
		float radioCilindreo = 1.2f;

		modelCil[0] = cos(angle) * radioCilindreo; modelCil[2] = sin(angle) * radioCilindreo;
		modelCil[8] = -sin(angle) * radioCilindreo; modelCil[10] = cos(angle) * radioCilindreo;
		modelCil[5] = radioCilindreo;

		modelCil[12] = 1.5f;
		modelCil[14] = -3.5f;
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, modelCil);
		glBindVertexArray(VAOs[1]);
		glDrawArrays(GL_POINTS, 0, verticesCilindro.size() / 3);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	glDeleteVertexArrays(3, VAOs);
	glDeleteBuffers(3, VBOs);
	glDeleteBuffers(1, &EBO);
	glDeleteProgram(shaderProgram);

	glfwTerminate();

	return 0;
}