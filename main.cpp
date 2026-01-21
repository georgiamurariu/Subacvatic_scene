//
//  main.cpp
//  OpenGL_Shader_Example_step1
//
//  Created by CGIS on 02/11/16.
//  Copyright � 2016 CGIS. All rights reserved.
//

#if defined (__APPLE__)
	#define GLFW_INCLUDE_GLCOREARB
#else
	#define GLEW_STATIC
	#include <GL/glew.h>
#endif

#include <GLFW/glfw3.h>

#include <glm/glm.hpp>//core glm functionality
#include <glm/gtc/matrix_transform.hpp>//glm extension for generating common transformation matrices
#include <glm/gtc/type_ptr.hpp>
#include "stb_image.h"

#include <string>

#include "Shader.hpp"
#include "Camera.hpp"
#include "Model3D.hpp"
#include <filesystem>

int glWindowWidth = 800;
int glWindowHeight = 600;
int retina_width, retina_height;
GLFWwindow* glWindow = NULL;

const unsigned int SHADOW_WIDTH  = 512;
const unsigned int SHADOW_HEIGHT = 512;


GLuint shadowMapFBO;
GLuint depthMapTexture;
gps::Shader depthMapShader;

glm::mat4 model;
GLint modelLoc;

glm::vec3 cameraPosition(0.0f, 1.0f, 10.0f);


gps::Camera myCamera(
	cameraPosition,
	glm::vec3(0.0f, -0.1f, -1.0f),
	glm::vec3(0.0f, 1.0f, 0.0f)
);



float cameraSpeed = 0.01f;

bool pressedKeys[1024];
float angle = 0.0f;

gps::Model3D sand;
gps::Model3D turtle;
gps::Model3D rock;
gps::Model3D skoll;
gps::Model3D skoll1;
gps::Model3D coral;
gps::Model3D brain;
gps::Model3D horse;
gps::Model3D horse1;
gps::Model3D shell;
gps::Model3D ship;
gps::Model3D shark1;
gps::Model3D whale;
gps::Model3D ship1;

gps::Model3D submarine;
gps::Model3D r1Model;
gps::Model3D carModel;
gps::Model3D seaweedModel;
gps::Shader basicShader;
gps::Shader skyboxShader;

GLuint sandTexture;
GLuint planeVAO = 0;
GLuint planeVBO = 0;
GLuint planeEBO = 0;
GLuint rockTexture;
GLuint waterTexture;
GLuint skollTexture;
GLuint turtleTexture;
GLuint brainTexture;
GLuint horseTexture;
GLuint shellTexture;
GLuint sharkTexture;
GLuint submarineTexture;
GLuint carTexture;
GLuint seaweed;
gps::Model3D fishModel;
bool flatShading = false;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

float lastX = 400.0f;
float lastY = 300.0f;
bool firstMouse = true;
float mouseSensitivity = 0.1f;
bool topDownView = false;



std::vector<glm::vec3> horsePositions = {
	{8.0f, 2.5f,  2.0f},


};

std::vector<glm::vec3> horse1Positions = {
	{-7.0f, 2.5f,  2.0f},


};

std::vector<glm::vec3> skoll1Positions = {
	{-3.0f, 0.2f, -2.0f},
	{-20.0f, -0.4f, 5.0f},
	{-30.0f, -0.3f, -5.0f}
};

glm::vec3 turtleMoveDir(0.0f, 0.0f, 1.0f);
float turtleSpeed = 2.0f;

std::vector<glm::vec3> turtlePositions = {
	{ 5.0f, 0.5f,  4.0f },
	{ -9.5f, 0.5f, -3.5f },
	{ -1.0f, 0.5f,  -10.8f },
	{ 4.0f, 0.5f,  -15.5f },
{  -1.2f, 0.5f, 14.6f },
{  -9.1f, 0.5f, 16.1f },
{   7.9f, 0.5f, 19.3f },
{  10.8f, 0.5f, 16.9f },
};

struct SharkInstance {
	glm::vec3 position;
	float scale;
};


std::vector<SharkInstance> sharks = {
	{ glm::vec3(0.0f,  -30.0f,  0.0f), 0.1f },
	{glm::vec3(0.0f,  -35.0f,  0.0f), 0.1f },

};

struct R1Instance {
	glm::vec3 pos;
	float     scale;
};

std::vector<R1Instance> r1Instances = {
	{ {-27.0f, 0.0f, -25.0f}, 0.2f },
	{ {30.0f, 0.0f, -25.0f}, 0.2f },
};

std::vector<glm::vec3> seaweedPositions = {
	{  3.0f, 0.2f, 20.0f },
	{  5.5f, 0.2f, 19.0f },
	{  1.5f, 0.2f, 21.5f },
	{ -2.0f, 0.2f, 18.5f },
	{ -4.0f, 0.2f, 20.2f },
	{  0.0f, 0.2f, 17.8f },
{ -21.4f, 0.2f, 19.8f },
   { -16.7f, 0.2f, 14.9f },
   { -12.3f, 0.2f, 22.6f },
   { -18.9f, 0.2f, 11.7f },
   { -25.1f, 0.2f, 17.3f },
   {  14.6f, 0.2f, 10.9f },
   {  19.8f, 0.2f, 16.4f },
   {  23.2f, 0.2f, 12.1f },
   {  17.1f, 0.2f, 21.8f },
   {  28.4f, 0.2f, 18.7f }

};

std::vector<glm::vec3> carPositions = {
	{  0.0f, 1.0f, -25.0f },
	{  -27.0f, 1.0f, 25.0f },
	{ 27.0f, 1.0f, 30.0f },

};

std::vector<glm::vec3> fishPositions = {
	{ -27.0f, 10.0f, 15.0f },
	{ -30.0f,  9.8f, 30.0f },

	{ 29.5f, 10.0f, 17.0f },
	{ 24.0f, 10.5f, 17.5f },
};
std::vector<glm::vec3> coralPositions = {
	glm::vec3(6.1f, -0.2f, -1.0f),
	glm::vec3(3.2f, -0.8f, -1.0f),
	glm::vec3(2.2f, -1.0f, 0.5f),
	glm::vec3(7.5f, -0.7f, -1.0f),
	glm::vec3(9.0f, -0.7f, 2.0f),
	glm::vec3(-7.0f, -0.7f, 2.0f),
	glm::vec3(-3.0f, -0.9f, 2.0f),
	glm::vec3(-9.0f, 0.4f, -10.0f),
	glm::vec3(-8.0f, 0.4f, -11.0f),
};

std::vector<glm::vec3> brainPositions = {
	{4.0f, -0.5f, -4.0f},
	{7.0f, -1.2f, 0.0f},
	{8.0f, 0.0f, -4.0f},
	{9.0f, -1.2f, 2.0f},
{-8.0f, -1.2f, 2.0f},
{-10.0f, 1.0f, -6.0f},
{-5.0f, 1.0f, -14.0f},

  { -13.2f, -1.2f, 31.8f },
  { -27.9f, -1.2f, 24.6f },
  { -18.6f, -1.2f, 37.2f },
  { -32.4f, -1.2f, 21.3f },
  { -16.8f, -1.2f, 28.1f },

  {  14.3f, -1.2f, 29.4f },
  {  23.7f, -1.2f, 26.1f },
  {  26.2f, -1.2f, 33.1f },
  {  17.4f, -1.2f, 21.9f },
  {  28.6f, -1.2f, 38.4f }
};

void initTexturedPlane()
{

	float vertices[] = {
		// pos                // normal         // uv
		-1.0f, 0.0f, -1.0f,    0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
		 1.0f, 0.0f, -1.0f,    0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
		 1.0f, 0.0f,  1.0f,    0.0f, 1.0f, 0.0f,   1.0f, 1.0f,
		-1.0f, 0.0f,  1.0f,    0.0f, 1.0f, 0.0f,   0.0f, 1.0f
	};

	unsigned int indices[] = {
		0, 1, 2,
		2, 3, 0
	};

	glGenVertexArrays(1, &planeVAO);
	glGenBuffers(1, &planeVBO);
	glGenBuffers(1, &planeEBO);

	glBindVertexArray(planeVAO);

	glBindBuffer(GL_ARRAY_BUFFER, planeVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, planeEBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);


	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);


	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);


	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	glBindVertexArray(0);
}

bool sphereCollision(
	const glm::vec3& a, float ra,
	const glm::vec3& b, float rb)
{
	return glm::length(a - b) < (ra + rb);
}
float cameraRadius = 0.6f;

float rockRadius   = 1.5f;
float coralRadius  = 0.8f;
float brainRadius  = 2.0f;
float shipRadius   = 2.5f;
float submarineRadius = 2.0f;
bool cameraCollides(const glm::vec3& nextCamPos)
{
	// ROCK
	glm::vec3 rockPos(5.0f, 0.0f, 0.0f);
	if (sphereCollision(nextCamPos, cameraRadius, rockPos, rockRadius))
		return true;

	// CORAL
	for (const auto& pos : coralPositions)
		if (sphereCollision(nextCamPos, cameraRadius, pos, coralRadius))
			return true;

	// BRAIN
	for (const auto& pos : brainPositions)
		if (sphereCollision(nextCamPos, cameraRadius, pos, brainRadius))
			return true;

	// SHIP
	glm::vec3 shipPos(-12.0f, -0.2f, 4.0f);
	if (sphereCollision(nextCamPos, cameraRadius, shipPos, shipRadius))
		return true;

	// SUBMARINE
	glm::vec3 submarinePos(10.0f, 3.0f, -10.0f);
	if (sphereCollision(nextCamPos, cameraRadius, submarinePos, submarineRadius))
		return true;

	return false;
}


void initShadowMap()
{
	glGenFramebuffers(1, &shadowMapFBO);

	glGenTextures(1, &depthMapTexture);
	glBindTexture(GL_TEXTURE_2D, depthMapTexture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT,
				 SHADOW_WIDTH, SHADOW_HEIGHT,
				 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	float borderColor[] = {1.0f, 1.0f, 1.0f, 1.0f};
	glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

	glBindFramebuffer(GL_FRAMEBUFFER, shadowMapFBO);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
						   GL_TEXTURE_2D, depthMapTexture, 0);

	glDrawBuffer(GL_NONE);
	glReadBuffer(GL_NONE);

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

glm::mat4 computeLightSpaceTrMatrix()
{
	glm::vec3 lightDir = glm::normalize(glm::vec3(-2.0f, 4.0f, -1.0f));

	glm::vec3 sceneCenter(0.0f, 0.0f, 10.0f);

	glm::vec3 lightPos = sceneCenter - lightDir * 80.0f;

	glm::mat4 lightView = glm::lookAt(
		lightPos,
		sceneCenter,
		glm::vec3(0.0f, 1.0f, 0.0f)
	);

	glm::mat4 lightProjection = glm::ortho(-40, 40, -40, 40, 1, 120);


	return lightProjection * lightView;
}


void windowResizeCallback(GLFWwindow* window, int width, int height)
{
	glfwGetFramebufferSize(window, &retina_width, &retina_height);

	glViewport(0, 0, retina_width, retina_height);

	glm::mat4 projection = glm::perspective(
		glm::radians(55.0f),
		(float)retina_width / (float)retina_height,
		0.1f,
		500.0f
	);

	basicShader.useShaderProgram();
	GLint projLoc = glGetUniformLocation(basicShader.shaderProgram, "projection");
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
}


void keyboardCallback(GLFWwindow* window, int key, int scancode, int action, int mode) {

	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {

		glfwSetWindowShouldClose(window, GL_TRUE);
	}

	if (key == GLFW_KEY_T && action == GLFW_PRESS)
	{
		topDownView = !topDownView;

		if (topDownView)
			myCamera.setTopDownView();
		else
			myCamera = gps::Camera(
				glm::vec3(0.0f, 1.0f, 10.0f),
				glm::vec3(0.0f, -0.1f, -1.0f),
				glm::vec3(0.0f, 1.0f, 0.0f)
			);
	}

	if (key == GLFW_KEY_P && action == GLFW_PRESS)
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	if (key == GLFW_KEY_O && action == GLFW_PRESS)
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	if (key >= 0 && key < 1024)	{

		if (action == GLFW_PRESS) {
			pressedKeys[key] = true;
		}
		else if (action == GLFW_RELEASE) {
			pressedKeys[key] = false;
		}
	}

	if (key == GLFW_KEY_F && action == GLFW_PRESS) {
		flatShading = !flatShading;
	}

}

void mouseCallback(GLFWwindow* window, double xpos, double ypos)
{
	if (firstMouse) {
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}

	float xoffset = xpos - lastX;
	float yoffset = lastY - ypos;

	lastX = xpos;
	lastY = ypos;

	xoffset *= mouseSensitivity;
	yoffset *= mouseSensitivity;

	myCamera.rotate(yoffset, xoffset);
}


void processMovement()
{
	float speed = 5.0f * deltaTime;
	glm::vec3 camPos = myCamera.getPosition();

	if (pressedKeys[GLFW_KEY_W]) {
		glm::vec3 nextPos = camPos + glm::vec3(0.0f, 0.0f, -speed);
		if (!cameraCollides(nextPos))
			myCamera.move(gps::MOVE_FORWARD, speed);
	}

	if (pressedKeys[GLFW_KEY_S]) {
		glm::vec3 nextPos = camPos + glm::vec3(0.0f, 0.0f, speed);
		if (!cameraCollides(nextPos))
			myCamera.move(gps::MOVE_BACKWARD, speed);
	}

	if (pressedKeys[GLFW_KEY_A]) {
		glm::vec3 nextPos = camPos + glm::vec3(-speed, 0.0f, 0.0f);
		if (!cameraCollides(nextPos))
			myCamera.move(gps::MOVE_LEFT, speed);
	}

	if (pressedKeys[GLFW_KEY_D]) {
		glm::vec3 nextPos = camPos + glm::vec3(speed, 0.0f, 0.0f);
		if (!cameraCollides(nextPos))
			myCamera.move(gps::MOVE_RIGHT, speed);
	}

	float rotateSpeed = 120.0f * deltaTime;

	if (pressedKeys[GLFW_KEY_UP])
		myCamera.rotate( rotateSpeed, 0.0f );

	if (pressedKeys[GLFW_KEY_DOWN])
		myCamera.rotate( -rotateSpeed, 0.0f );

	if (pressedKeys[GLFW_KEY_LEFT])
		myCamera.rotate( 0.0f, -rotateSpeed );

	if (pressedKeys[GLFW_KEY_RIGHT])
		myCamera.rotate( 0.0f, rotateSpeed );

	float tSpeed = turtleSpeed * deltaTime;

	if (pressedKeys[GLFW_KEY_I]) {
		for (auto& pos : turtlePositions)
			pos += turtleMoveDir * tSpeed;
	}

	if (pressedKeys[GLFW_KEY_K]) {
		for (auto& pos : turtlePositions)
			pos -= turtleMoveDir * tSpeed;
	}

	if (pressedKeys[GLFW_KEY_J]) {
		float angle = glm::radians(60.0f) * deltaTime;
		glm::mat4 R = glm::rotate(glm::mat4(1.0f), angle, glm::vec3(0,1,0));
		turtleMoveDir = glm::normalize(glm::vec3(R * glm::vec4(turtleMoveDir, 0.0f)));
	}

	if (pressedKeys[GLFW_KEY_L]) {
		float angle = -glm::radians(60.0f) * deltaTime;
		glm::mat4 R = glm::rotate(glm::mat4(1.0f), angle, glm::vec3(0,1,0));
		turtleMoveDir = glm::normalize(glm::vec3(R * glm::vec4(turtleMoveDir, 0.0f)));
	}
}



bool initOpenGLWindow() {

	if (!glfwInit()) {
		fprintf(stderr, "ERROR: could not start GLFW3\n");
		return false;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


	glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_TRUE);


    glfwWindowHint(GLFW_SAMPLES, 4);

	glWindow = glfwCreateWindow(glWindowWidth, glWindowHeight, "OpenGL Texturing", NULL, NULL);

	if (!glWindow) {
		fprintf(stderr, "ERROR: could not open window with GLFW3\n");
		glfwTerminate();
		return false;
	}

	glfwSetWindowSizeCallback(glWindow, windowResizeCallback);
    glfwSetKeyCallback(glWindow, keyboardCallback);
    glfwSetCursorPosCallback(glWindow, mouseCallback);
  glfwSetInputMode(glWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	glfwMakeContextCurrent(glWindow);

	glfwSwapInterval(0);

#if not defined (__APPLE__)
	// start GLEW extension handler
	glewExperimental = GL_TRUE;
	glewInit();
#endif

	const GLubyte* renderer = glGetString(GL_RENDERER);
	const GLubyte* version = glGetString(GL_VERSION);
	printf("Renderer: %s\n", renderer);
	printf("OpenGL version supported %s\n", version);


	glfwGetFramebufferSize(glWindow, &retina_width, &retina_height);

	return true;
}

GLuint ReadTextureFromFile(const char* file_name) {

	int x, y, n;
	int force_channels = 4;
	unsigned char* image_data = stbi_load(file_name, &x, &y, &n, force_channels);
	printf("Loaded texture %s: %dx%d\n", file_name, x, y);


	if (!image_data) {
		fprintf(stderr, "ERROR: could not load %s\n", file_name);
		return false;
	}

	if ((x & (x - 1)) != 0 || (y & (y - 1)) != 0) {
		fprintf(
			stderr, "WARNING: texture %s is not power-of-2 dimensions\n", file_name
		);
	}

	int width_in_bytes = x * 4;
	unsigned char *top = NULL;
	unsigned char *bottom = NULL;
	unsigned char temp = 0;
	int half_height = y / 2;

	for (int row = 0; row < half_height; row++) {

		top = image_data + row * width_in_bytes;
		bottom = image_data + (y - row - 1) * width_in_bytes;

		for (int col = 0; col < width_in_bytes; col++) {

			temp = *top;
			*top = *bottom;
			*bottom = temp;
			top++;
			bottom++;
		}
	}

	GLuint textureID;
	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_2D, textureID);
	glTexImage2D(
	GL_TEXTURE_2D,
	0,
	GL_RGBA,
	x, y,
	0,
	GL_RGBA,
	GL_UNSIGNED_BYTE,
	image_data
);

	glGenerateMipmap(GL_TEXTURE_2D);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glBindTexture(GL_TEXTURE_2D, 0);

	return textureID;
}

void renderDepthPass(gps::Shader& depthShader)
{	 depthShader.useShaderProgram();
    GLint modelLoc = glGetUniformLocation(depthShader.shaderProgram, "model");


    // SAND
    glm::mat4 modelSand = glm::mat4(1.0f);
    modelSand = glm::scale(modelSand, glm::vec3(50.0f));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelSand));
    glBindVertexArray(planeVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);


    // TURTLES
    for (const auto& pos : turtlePositions)
    {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, pos);
        model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1,0,0));
        model = glm::scale(model, glm::vec3(0.02f));
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        turtle.Draw(depthShader);
    }

    // SUBMARINE
    glm::mat4 modelSub = glm::mat4(1.0f);
    modelSub = glm::translate(modelSub, glm::vec3(10.0f, 3.0f, -10.0f));
    modelSub = glm::rotate(modelSub, glm::radians(-90.0f), glm::vec3(1,0,0));
    modelSub = glm::rotate(modelSub, glm::radians(90.0f), glm::vec3(1,0,0));
    modelSub = glm::scale(modelSub, glm::vec3(0.09f));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelSub));
    submarine.Draw(depthShader);

}


void renderScene() {
	glEnable(GL_DEPTH_TEST);
	GLint modelLoc = glGetUniformLocation(basicShader.shaderProgram, "model");
	GLint diffLoc= glGetUniformLocation(basicShader.shaderProgram, "diffuseTexture");
	GLint water= glGetUniformLocation(basicShader.shaderProgram, "isWater");
	GLint UV= glGetUniformLocation(basicShader.shaderProgram, "uvScale");
	GLint texture=glGetUniformLocation(basicShader.shaderProgram, "useTexture");

	depthMapShader.useShaderProgram();

	glm::mat4 lightSpaceMatrix = computeLightSpaceTrMatrix();
	glUniformMatrix4fv(
		glGetUniformLocation(depthMapShader.shaderProgram, "lightSpaceTrMatrix"),
		1, GL_FALSE, glm::value_ptr(lightSpaceMatrix)
	);

	glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
	glBindFramebuffer(GL_FRAMEBUFFER, shadowMapFBO);
	glClear(GL_DEPTH_BUFFER_BIT);


	renderDepthPass(depthMapShader);

	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	int fbWidth, fbHeight;
	glfwGetFramebufferSize(glWindow, &fbWidth, &fbHeight);
	glViewport(0, 0, fbWidth, fbHeight);


	glClearColor(0.0f, 0.25f, 0.35f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	basicShader.useShaderProgram();
	glUniform1f(
	glGetUniformLocation(basicShader.shaderProgram, "clipHeight"),
	0.0f
);

	glUniform1i(
	glGetUniformLocation(basicShader.shaderProgram, "useFlatShading"),
	flatShading ? 1 : 0
);

	glUniformMatrix4fv(
	glGetUniformLocation(basicShader.shaderProgram, "lightSpaceTrMatrix"),
	1, GL_FALSE, glm::value_ptr(lightSpaceMatrix)
);
	glActiveTexture(GL_TEXTURE3);
	glBindTexture(GL_TEXTURE_2D, depthMapTexture);
	glUniform1i(
		glGetUniformLocation(basicShader.shaderProgram, "shadowMap"),
		3
	);

	glActiveTexture(GL_TEXTURE0);

	glUniform1f(
		UV,
		8.0f
	);


	// MATRICES
	glm::mat4 view = myCamera.getViewMatrix();
	glUniformMatrix4fv(
		glGetUniformLocation(basicShader.shaderProgram, "view"),
		1, GL_FALSE, glm::value_ptr(view)
	);


	glm::vec3 camPos = myCamera.getPosition();
	glUniform3fv(
		glGetUniformLocation(basicShader.shaderProgram, "viewPos"),
		1, glm::value_ptr(camPos)
	);

	// SUBMARINE POINT LIGHT

	glm::vec3 submarineLightLocal(-45.5f, 35.8f, 0.0f);

	glm::vec3 submarinePos(10.0f, 3.0f, -10.0f);

	glm::vec3 submarineLightWorld = submarinePos + submarineLightLocal;

	glUniform3fv(
		glGetUniformLocation(basicShader.shaderProgram, "pointLightPos"),
		1,
		glm::value_ptr(submarineLightWorld)
	);

	glUniform3f(
		glGetUniformLocation(basicShader.shaderProgram, "pointLightColor"),
		1.0f, 0.95f, 0.8f   // lumină caldă, de far
	);

	glUniform1f(glGetUniformLocation(basicShader.shaderProgram, "constant"), 1.0f);
	glUniform1f(glGetUniformLocation(basicShader.shaderProgram, "linear"), 0.02f);
	glUniform1f(glGetUniformLocation(basicShader.shaderProgram, "quadratic"), 0.002f);



	// LIGHT
	glm::vec3 sunDir = glm::normalize(glm::vec3(-2.0f, 4.0f, -1.0f));

	glUniform3fv(
		glGetUniformLocation(basicShader.shaderProgram, "dirLightDir"),
		1,
		glm::value_ptr(sunDir)
	);

	glUniform3f(
		glGetUniformLocation(basicShader.shaderProgram, "dirLightColor"),
		0.5f, 0.7f, 0.8f
	);

	glUniform1f(
		glGetUniformLocation(basicShader.shaderProgram, "ambientStrength"),
		0.3f
	);

	// FOG
	glUniform3f(glGetUniformLocation(basicShader.shaderProgram, "fogColor"),
	0.02f, 0.30f, 0.40f);

	glUniform1f(glGetUniformLocation(basicShader.shaderProgram, "fogStart"), 8.0f);
	glUniform1f(glGetUniformLocation(basicShader.shaderProgram, "fogEnd"),   60.0f);

	glUniform1i(texture, 1);

	glActiveTexture(GL_TEXTURE0);


	// SAND
	glDisable(GL_BLEND);
	glUniform1i(water, 0);

	glBindTexture(GL_TEXTURE_2D, sandTexture);
	glUniform1i(diffLoc, 0);

	glUniform1f(UV, 50.0f);

	glm::mat4 modelSand = glm::mat4(1.0f);
	modelSand = glm::scale(modelSand, glm::vec3(50.0f));

	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelSand));

	glBindVertexArray(planeVAO);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
	glBindVertexArray(0);


	// WATER
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glUniform1i(water, 1);
	glUniform1f(glGetUniformLocation(basicShader.shaderProgram, "waterAlpha"), 0.15f);

	glBindTexture(GL_TEXTURE_2D, waterTexture);
	glUniform1i(
		diffLoc,
		0
	);

	glUniform1f(
		UV,
		50.0f
	);

	glm::mat4 modelWater = glm::mat4(1.0f);
	modelWater = glm::translate(modelWater, glm::vec3(0.0f, 0.04f, 0.0f));
	modelWater = glm::scale(modelWater, glm::vec3(50.0f));

	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelWater));

	glEnable(GL_POLYGON_OFFSET_FILL);
	glPolygonOffset(-1.0f, -1.0f);

	glBindVertexArray(planeVAO);
	glDepthMask(GL_FALSE);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
	glDepthMask(GL_TRUE);

	glBindVertexArray(0);

	glDisable(GL_POLYGON_OFFSET_FILL);
	glDisable(GL_BLEND);

	glUniform1i(
		water,
		0
	);
	glUniform1f(
		glGetUniformLocation(basicShader.shaderProgram, "waterAlpha"),
		1.0f
	);

	glUniform1f(
			UV,
			1.0f
		);

	// SKOLL1

	glBindTexture(GL_TEXTURE_2D, skollTexture);
	glUniform1i(
		diffLoc,
		0
	);

	for (const auto& pos : skoll1Positions)
	{float dist = glm::length(camPos - pos);
		if (dist > 50.0f) continue;
		glm::mat4 modelSkoll = glm::mat4(1.0f);

		modelSkoll = glm::translate(modelSkoll, pos);

		modelSkoll = glm::rotate(
			modelSkoll,
			glm::radians(0.0f),
			glm::vec3(0.0f, 1.0f, 0.0f)
		);

		modelSkoll = glm::scale(
			modelSkoll,
			glm::vec3(0.004f)
		);

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelSkoll));

		skoll1.Draw(basicShader);
	}

	// TURTLES

	glBindTexture(GL_TEXTURE_2D, turtleTexture);
	glUniform1i(
		diffLoc,
		0
	);

	for (const auto& pos : turtlePositions)
	{
		float dist = glm::length(camPos - pos);
		if (dist > 50.0f) continue;
		glm::mat4 modelTurtle = glm::mat4(1.0f);

		modelTurtle = glm::translate(modelTurtle, pos);

		float yaw = atan2(turtleMoveDir.x, turtleMoveDir.z);

		modelTurtle = glm::rotate(
			modelTurtle,
			yaw,
			glm::vec3(0.0f, 1.0f, 0.0f)
		);

		modelTurtle = glm::scale(
			modelTurtle,
			glm::vec3(0.02f)
		);

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelTurtle));

		turtle.Draw(basicShader);
	}

	// HORSES

	glBindTexture(GL_TEXTURE_2D, horseTexture);
	glUniform1i(
		diffLoc,
		0
	);


	for (const auto& pos : horsePositions)
	{float dist = glm::length(camPos - pos);
		if (dist > 30.0f) continue;
		glm::mat4 modelHorse = glm::mat4(1.0f);

		modelHorse = glm::translate(modelHorse, pos);

		modelHorse = glm::rotate(
			modelHorse,
			glm::radians(90.0f),
			glm::vec3(0.0f, 1.0f, 0.0f)
		);

		modelHorse = glm::scale(
			modelHorse,
			glm::vec3(0.09f)
		);

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelHorse));


		horse.Draw(basicShader);
	}

	//  HORSES1
	glBindTexture(GL_TEXTURE_2D, horseTexture);
	glUniform1i(
		diffLoc,
		0
	);

	for (const auto& pos : horse1Positions)
	{float dist = glm::length(camPos - pos);
		if (dist > 30.0f) continue;
		glm::mat4 modelHorse = glm::mat4(1.0f);

		modelHorse = glm::translate(modelHorse, pos);

		modelHorse = glm::rotate(
			modelHorse,
			glm::radians(-90.0f),
			glm::vec3(0.0f, 1.0f, 0.0f)
		);

		modelHorse = glm::scale(
			modelHorse,
			glm::vec3(0.09f)
		);

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelHorse));


		horse.Draw(basicShader);
	}


	// ROCK

	glBindTexture(GL_TEXTURE_2D, rockTexture);
	glUniform1i(
		diffLoc,
		0
	);

	glm::mat4 modelRock = glm::mat4(1.0f);
	modelRock = glm::translate(modelRock, glm::vec3(5.0f, 0.0f, 0.0f));
	modelRock = glm::scale(modelRock, glm::vec3(0.2f));

	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelRock));

	rock.Draw(basicShader);

	// CORAL
	for (const auto& pos : coralPositions)
	{  float dist = glm::length(camPos - pos);
		if (dist > 45.0f) continue;
		glm::mat4 modelCoral = glm::mat4(1.0f);

		modelCoral = glm::translate(modelCoral, pos);
		modelCoral = glm::scale(modelCoral, glm::vec3(0.02f));

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelCoral));


		coral.Draw(basicShader);
	}


	//  BRAIN

	glBindTexture(GL_TEXTURE_2D, brainTexture);
	glUniform1i(
		diffLoc,
		0
	);

	for (auto& pos : brainPositions) {
		float dist = glm::length(camPos - pos);
		if (dist > 35.0f) continue;
		glm::mat4 modelBrain = glm::mat4(1.0f);
		modelBrain = glm::translate(modelBrain, pos);
		modelBrain = glm::scale(modelBrain, glm::vec3(4.0f));

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelBrain));


		brain.Draw(basicShader);
	}



	// SHELL
	glBindTexture(GL_TEXTURE_2D, shellTexture);
	glUniform1i(
		diffLoc,
		0
	);

	glm::mat4 modelShell = glm::mat4(1.0f);

	modelShell = glm::translate(
		modelShell,
		glm::vec3(-8.0f, 3.8f, 4.0f)
	);

	modelShell = glm::rotate(
		modelShell,
		glm::radians(-90.0f),
		glm::vec3(1.0f, 0.0f, 0.0f)
	);

	modelShell = glm::scale(
		modelShell,
		glm::vec3(0.5f)
	);

	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelShell));


	shell.Draw(basicShader);

	//SHARKS

	glBindTexture(GL_TEXTURE_2D, sharkTexture);
	glUniform1i(
		diffLoc,
		0
	);


	int n = (int)sharks.size();
	for (int i = 0; i < n; i++) {
		float dist = glm::length(camPos - sharks[i].position);
		if (dist > 50.0f) continue;
		const auto& s = sharks[i];

		float t = glfwGetTime();

		float radius = 12.0f;
		float speed  = -0.2f;
		float angleStep = glm::two_pi<float>() / (float)n;
		float angle = t * speed + i * angleStep;

		float x = cos(angle) * radius;
		float z = sin(angle) * radius;

		float y = 12.0f + sin(t * 1.5f) * 0.4f;

		glm::mat4 modelShark = glm::mat4(1.0f);

		modelShark = glm::translate(
			modelShark,
			glm::vec3(x, y, z)
		);

		modelShark = glm::rotate(
			modelShark,
			-angle + glm::half_pi<float>(),
			glm::vec3(0.0f, 1.0f, 0.0f)
		);

		modelShark = glm::rotate(
			modelShark,
			glm::radians(180.0f),
			glm::vec3(0.0f, 0.0f, 1.0f)
		);
		modelShark = glm::rotate(
			modelShark,
			glm::radians(180.0f),
			glm::vec3(1.0f, 0.0f, 0.0f)
		);

		modelShark = glm::rotate(
			modelShark,
			sin(t * 2.0f) * glm::radians(5.0f),
			glm::vec3(0.0f, 0.0f, 1.0f)
		);

		modelShark = glm::scale(
			modelShark,
			glm::vec3(s.scale)
		);

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelShark));

		shark1.Draw(basicShader);
	}

		// SHIP
		glm::mat4 modelShip = glm::mat4(1.0f);

		modelShip = glm::translate(
			modelShip,
			glm::vec3(-12.0f, -0.2f, 4.0f)
		);

		modelShip = glm::rotate(
		modelShip,
		glm::radians(-90.0f),
		glm::vec3(1.0f, 0.0f, 0.0f) // X axis
	);

		modelShip = glm::scale(
			modelShip,
			glm::vec3(0.7f)
		);

	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelShip));

		ship.Draw(basicShader);


		//  SUBMARINE

		glm::mat4 modelSub = glm::mat4(1.0f);

		modelSub = glm::translate(
			modelSub,
			glm::vec3(10.0f, 3.0f, -10.0f)
		);

		modelSub = glm::rotate(
			modelSub,
			glm::radians(-90.0f),
			glm::vec3(1.0f, 0.0f, 0.0f)
		);

		modelSub = glm::rotate(
			modelSub,
			glm::radians(90.0f),
			glm::vec3(1.0f, 0.0f, 0.0f)
		);

		modelSub = glm::scale(
			modelSub,
			glm::vec3(0.09f)
		);

		glm::vec4 lightWorld4 =
		modelSub * glm::vec4(submarineLightLocal, 1.0f);

		glm::vec3 finalLightPos = glm::vec3(lightWorld4);

		glUniform3fv(
			glGetUniformLocation(basicShader.shaderProgram, "pointLightPos"),
			1,
			glm::value_ptr(finalLightPos)
		);


	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelSub));


		glm::vec3 localSpotDir = glm::vec3(-1.0f, 1.0f, 0.0f);
		glm::vec3 worldSpotDir = glm::normalize(
			glm::mat3(modelSub) * localSpotDir
		);

		glUniform3fv(
			glGetUniformLocation(basicShader.shaderProgram, "spotDir"),
			1,
			glm::value_ptr(worldSpotDir)
		);

		glUniform1f(
			glGetUniformLocation(basicShader.shaderProgram, "cutOff"),
			glm::cos(glm::radians(10.0f))   // interior
		);

		glUniform1f(
			glGetUniformLocation(basicShader.shaderProgram, "outerCutOff"),
			glm::cos(glm::radians(20.0f))   // exterior → con larg
		);

		submarine.Draw(basicShader);

	// RUINS

	for (const auto& inst : r1Instances) {
		float dist = glm::length(camPos - inst.pos);
		if (dist > 70.0f) continue;
		glm::mat4 modelR1(1.0f);
		modelR1 = glm::translate(modelR1, inst.pos);
		modelR1 = glm::scale(modelR1, glm::vec3(inst.scale));

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelR1));
		r1Model.Draw(basicShader);
	}

	// CARS
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, carTexture);
	glUniform1i(
		diffLoc,
		1
	);

	for (size_t i = 0; i < carPositions.size(); i++) {
		float dist = glm::length(camPos - carPositions[i]);
		if (dist > 50.0f) continue;
		glm::mat4 modelCar(1.0f);

		modelCar = glm::translate(modelCar, carPositions[i]);
		modelCar = glm::scale(modelCar, glm::vec3(0.6f));

		if (i % 2 == 1) {
			modelCar = glm::rotate(
				modelCar,
				glm::radians(180.0f),
				glm::vec3(0, 1, 0)
			);
		}

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelCar));


		carModel.Draw(basicShader);
	}

	// SEAWEED
	glBindTexture(GL_TEXTURE_2D, seaweed);
	for (size_t i = 0; i < seaweedPositions.size(); i++) {
		float dist = glm::length(camPos - seaweedPositions[i]);
		if (dist > 50.0f) continue;
		glm::mat4 seaweedModelMatrix = glm::mat4(1.0f);

		seaweedModelMatrix = glm::translate(
			seaweedModelMatrix,
			seaweedPositions[i]
		);

		seaweedModelMatrix = glm::scale(
			seaweedModelMatrix,
			glm::vec3(1.0f)
		);

		seaweedModelMatrix = glm::rotate(
			seaweedModelMatrix,
			glm::radians(-180.0f),
			glm::vec3(0.0f, 1.0f, 0.0f)
		);

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(seaweedModelMatrix));


		seaweedModel.Draw(basicShader);
	}

	// FISH
	for (size_t i = 0; i < fishPositions.size(); i++) {
		float dist = glm::length(camPos - fishPositions[i]);
		if (dist > 50.0f) continue;
		glm::mat4 modelFish(1.0f);

		modelFish = glm::translate(
			modelFish,
			fishPositions[i]
		);

		modelFish = glm::scale(
			modelFish,
			glm::vec3(2.2f)
		);

		float rotY = (i % 2 == 0) ? 90.0f : -90.0f;
		modelFish = glm::rotate(
			modelFish,
			glm::radians(rotY),
			glm::vec3(0.0f, 1.0f, 0.0f)
		);

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelFish));


		fishModel.Draw(basicShader);
	}
	//  SHIP1

	glm::mat4 modelShip1 = glm::mat4(1.0f);

	modelShip1 = glm::translate(
		modelShip1,
		glm::vec3(10.0f, -0.5f, 30.0f)
	);

	modelShip1 = glm::rotate(
		modelShip1,
		glm::radians(90.0f),
		glm::vec3(0.0f, 1.0f, 0.0f)
	);

	modelShip1 = glm::scale(
		modelShip1,
		glm::vec3(0.6f)
	);

	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelShip1));


	ship1.Draw(basicShader);


		glBindTexture(GL_TEXTURE_2D, 0);
	}



void cleanup(){

    glfwDestroyWindow(glWindow);

    glfwTerminate();
}
int main(int argc, const char * argv[])
{
	std::cout << "CWD = " << std::filesystem::current_path() << std::endl;
    if (!initOpenGLWindow()) {
        glfwTerminate();
        return 1;
    }

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    basicShader.loadShader("shaders/basic.vert", "shaders/basic.frag");
	depthMapShader.loadShader(
		"shaders/shadows/shadowMap.vert",
		"shaders/shadows/shadowMap.frag"
	);

    basicShader.useShaderProgram();

	sandTexture = ReadTextureFromFile("textures/sand_diffuse.png");
	rockTexture = ReadTextureFromFile("textures/rock_diffuse.png");
	waterTexture = ReadTextureFromFile("textures/water_diffuse.png");
	skollTexture = ReadTextureFromFile("textures/skoll_albedo.png");
	turtleTexture = ReadTextureFromFile("textures/turtle_diffuse.png");
	brainTexture = ReadTextureFromFile("textures/brain.png");
	horseTexture = ReadTextureFromFile("textures/horse.png");
	shellTexture = ReadTextureFromFile("textures/shell.png");
	sharkTexture = ReadTextureFromFile("textures/shark.png");
	submarineTexture = ReadTextureFromFile("textures/submarine.png");
	carTexture = ReadTextureFromFile("textures/car.png");
seaweed=ReadTextureFromFile("textures/FrondStem_SS.png");

	glBindTexture(GL_TEXTURE_2D, rockTexture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	glBindTexture(GL_TEXTURE_2D, 0);

	basicShader.useShaderProgram();
	glUniform1i(glGetUniformLocation(basicShader.shaderProgram, "diffuseTexture"), 0);


	printf("sandTexture ID = %u\n", sandTexture);
	glBindTexture(GL_TEXTURE_2D, sandTexture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	glBindTexture(GL_TEXTURE_2D, 0);

	initTexturedPlane();

    glUniform1f(
        glGetUniformLocation(basicShader.shaderProgram, "ambientStrength"),
        0.15f
    );

    glUniform3f(
        glGetUniformLocation(basicShader.shaderProgram, "dirLightDir"),
        -0.3f, -1.0f, -0.2f
    );

    glUniform3f(
        glGetUniformLocation(basicShader.shaderProgram, "dirLightColor"),
        0.6f, 0.7f, 0.8f
    );

    glUniform3f(
        glGetUniformLocation(basicShader.shaderProgram, "fogColor"),
        0.05f, 0.1f, 0.2f
    );

    glUniform1f(
        glGetUniformLocation(basicShader.shaderProgram, "fogStart"),
        5.0f
    );

    glUniform1f(
        glGetUniformLocation(basicShader.shaderProgram, "fogEnd"),
        20.0f
    );

    glm::vec3 lightPos(2.0f, 4.0f, 2.0f);

    glUniform3fv(
        glGetUniformLocation(basicShader.shaderProgram, "lightPos"),
        1,
        glm::value_ptr(lightPos)
    );

    glUniform3f(
        glGetUniformLocation(basicShader.shaderProgram, "lightColor"),
        1.0f, 1.0f, 1.0f
    );

    glUniform3fv(
        glGetUniformLocation(basicShader.shaderProgram, "viewPos"),
        1,
        glm::value_ptr(cameraPosition)
    );

    sand.LoadModel("objects/sand.obj");
    turtle.LoadModel("objects/turtle.obj");
    rock.LoadModel("objects/rock.obj");
	skoll1.LoadModel("objects/skoll.obj");
	coral.LoadModel("objects/coral.obj");
	brain.LoadModel("objects/brain.obj");
	horse.LoadModel("objects/horse.obj");
	horse1.LoadModel("objects/horse1.obj");
	shell.LoadModel("objects/shell.obj");
	ship.LoadModel("objects/ship.obj");
	shark1.LoadModel("objects/shark1.obj");
	submarine.LoadModel("objects/submarine.obj");
	r1Model.LoadModel("objects/r1.obj");
	carModel.LoadModel("objects/car.obj");
	seaweedModel.LoadModel("objects/seaweed.obj");
	fishModel.LoadModel("objects/fish.obj");
	ship1.LoadModel("objects/ship1.obj");
    glm::mat4 projection = glm::perspective(
        glm::radians(55.0f),
        (float)retina_width / (float)retina_height,
        0.1f,
        500.0f
    );

    GLint projLoc = glGetUniformLocation(basicShader.shaderProgram, "projection");
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
	memset(pressedKeys, 0, sizeof(pressedKeys));

    while (!glfwWindowShouldClose(glWindow)) {

    	float currentFrame = (float)glfwGetTime();
    	deltaTime = currentFrame - lastFrame;
    	lastFrame = currentFrame;
    	glfwPollEvents();
        processMovement();

        glUniform1f(
            glGetUniformLocation(basicShader.shaderProgram, "time"),
            glfwGetTime()
        );

        renderScene();


        glfwSwapBuffers(glWindow);
    }

    cleanup();
    return 0;
}

