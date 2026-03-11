//
//  main.cpp
//  OpenGL Advances Lighting
//
//  Created by CGIS on 28/11/16.
//  Copyright � 2016 CGIS. All rights reserved.
//

#if defined (__APPLE__)
    #define GLFW_INCLUDE_GLCOREARB
    #define GL_SILENCE_DEPRECATION
#else
    #define GLEW_STATIC
    #include <GL/glew.h>
#endif

#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Shader.hpp"
#include "Model3D.hpp"
#include "SkyBox.hpp"
#include "Camera.hpp"

#include <iostream>

int glWindowWidth = 1920;
int glWindowHeight = 1000;
int retina_width, retina_height;
GLFWwindow* glWindow = NULL;

const unsigned int SHADOW_WIDTH = 8196;
const unsigned int SHADOW_HEIGHT = 8196;

glm::mat4 VestModel;
glm::mat4 OznModel;
glm::mat4 SheepModel;

bool SheepReleased = false;



float OznXPosition=0.0f;
float OznYPosition=200.0f;
float OznZPosition=-50.0f;

float SheepXPosition = 0.0f;
float SheepYPosition = 15.0f;
float SheepZPosition = -50.0f;

bool OznOn = false;
bool SheepOn = false;

glm::mat4 model;
GLuint modelLoc;
glm::mat4 view;
GLuint viewLoc;
glm::mat4 projection;
GLuint projectionLoc;
glm::mat3 normalMatrix;
GLuint normalMatrixLoc;
glm::mat4 lightRotation;

glm::vec3 lightDir;
GLuint lightDirLoc;
glm::vec3 lightColor;
GLuint lightColorLoc;

gps::Camera myCamera(
				glm::vec3(0.0f, 20.0f, 25.0f), 
				glm::vec3(0.0f, 20.0f, -50.0f),
				glm::vec3(0.0f, 30.0f, 0.0f));
float cameraSpeed = 1.25f;

bool pressedKeys[1024];
float angleY = 0.0f;
GLfloat lightAngle;

gps::Model3D nanosuit;
gps::Model3D ground;
gps::Model3D lightCube;
gps::Model3D screenQuad;
gps::Model3D vest;
gps::Model3D ozn;
gps::Model3D sheep;

gps::Shader myCustomShader;
gps::Shader lightShader;
gps::Shader screenQuadShader;
gps::Shader depthMapShader;

GLuint shadowMapFBO;
GLuint depthMapTexture;

bool showDepthMap;

GLuint textureID;
gps::SkyBox mySkyBox;
gps::Shader skyboxShader;

bool isResettingOzn = false; // Flag pentru a verifica dacă OZN-ul trebuie să se reseteze
float resetOznProgress = 0.0f; // Progresul mișcării OZN-ului
float resetOznSpeed = 0.05f; // Viteza de mișcare a OZN-ului

bool isResettingSheep = false; // Flag pentru a verifica dacă oaia trebuie să coboare
float resetSheepProgress = 0.0f; // Progresul coborârii oii
float resetSheepSpeed = 0.05f; // Viteza de coborâre a oii


GLenum glCheckError_(const char *file, int line) {
	GLenum errorCode;
	while ((errorCode = glGetError()) != GL_NO_ERROR)
	{
		std::string error;
		switch (errorCode)
		{
		case GL_INVALID_ENUM:                  error = "INVALID_ENUM"; break;
		case GL_INVALID_VALUE:                 error = "INVALID_VALUE"; break;
		case GL_INVALID_OPERATION:             error = "INVALID_OPERATION"; break;
		case GL_OUT_OF_MEMORY:                 error = "OUT_OF_MEMORY"; break;
		case GL_INVALID_FRAMEBUFFER_OPERATION: error = "INVALID_FRAMEBUFFER_OPERATION"; break;
		}
		std::cout << error << " | " << file << " (" << line << ")" << std::endl;
	}
	return errorCode;
}
#define glCheckError() glCheckError_(__FILE__, __LINE__)

void windowResizeCallback(GLFWwindow* window, int width, int height) {
	fprintf(stdout, "window resized to width: %d , and height: %d\n", width, height);
	//TODO	
}

void keyboardCallback(GLFWwindow* window, int key, int scancode, int action, int mode) {
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
		glfwSetWindowShouldClose(window, GL_TRUE);

	if (key == GLFW_KEY_M && action == GLFW_PRESS)
		showDepthMap = !showDepthMap;

	if (key == GLFW_KEY_O && action == GLFW_PRESS)
		OznOn = !OznOn;

	if (key == GLFW_KEY_U && action == GLFW_PRESS)
		SheepOn = !SheepOn;

	if (key == GLFW_KEY_P && action == GLFW_PRESS) {
		// Inițiem animațiile pentru resetarea OZN-ului și coborârea oii
		isResettingOzn = true;
		isResettingSheep = true;
		resetOznProgress = 0.0f;  // Începem mișcarea OZN-ului de la început
		resetSheepProgress = 0.0f; // Începem coborârea oii de la început
	}


	if (key >= 0 && key < 1024) {
		if (action == GLFW_PRESS)
			pressedKeys[key] = true;
		else if (action == GLFW_RELEASE)
			pressedKeys[key] = false;
	}
}




void mouseCallback(GLFWwindow* window, double xpos, double ypos) {

	myCamera.mouseCallback(window, xpos, ypos);

}

void processMovement()
{
	if (pressedKeys[GLFW_KEY_Q]) {
		angleY -= 1.0f;		
	}

	if (pressedKeys[GLFW_KEY_E]) {
		angleY += 1.0f;		
	}

	if (pressedKeys[GLFW_KEY_J]) {
		lightAngle -= 1.0f;		
	}

	if (pressedKeys[GLFW_KEY_L]) {
		lightAngle += 1.0f;
	}

	if (pressedKeys[GLFW_KEY_W]) {
		myCamera.move(gps::MOVE_FORWARD, cameraSpeed);		
	}

	if (pressedKeys[GLFW_KEY_S]) {
		myCamera.move(gps::MOVE_BACKWARD, cameraSpeed);		
	}

	if (pressedKeys[GLFW_KEY_A]) {
		myCamera.move(gps::MOVE_LEFT, cameraSpeed);		
	}

	if (pressedKeys[GLFW_KEY_D]) {
		myCamera.move(gps::MOVE_RIGHT, cameraSpeed);		
	}
	if (pressedKeys[GLFW_KEY_V]) {
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	}
	if (pressedKeys[GLFW_KEY_B]) {
		glPolygonMode(GL_FRONT_AND_BACK, GL_POINT);
	}
	if (pressedKeys[GLFW_KEY_N]) {
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	}
}

bool initOpenGLWindow()
{
	if (!glfwInit()) {
		fprintf(stderr, "ERROR: could not start GLFW3\n");
		return false;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    
    //window scaling for HiDPI displays
    glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_TRUE);

    //for sRBG framebuffer
    glfwWindowHint(GLFW_SRGB_CAPABLE, GLFW_TRUE);

    //for antialising
    glfwWindowHint(GLFW_SAMPLES, 4);

	glWindow = glfwCreateWindow(glWindowWidth, glWindowHeight, "OpenGL Shader Example", NULL, NULL);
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

	glfwSwapInterval(1);

#if not defined (__APPLE__)
    // start GLEW extension handler
    glewExperimental = GL_TRUE;
    glewInit();
#endif

	// get version info
	const GLubyte* renderer = glGetString(GL_RENDERER); // get renderer string
	const GLubyte* version = glGetString(GL_VERSION); // version as a string
	printf("Renderer: %s\n", renderer);
	printf("OpenGL version supported %s\n", version);

	//for RETINA display
	glfwGetFramebufferSize(glWindow, &retina_width, &retina_height);

	return true;
}

void initOpenGLState()
{
	glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
	glViewport(0, 0, retina_width, retina_height);

	glEnable(GL_DEPTH_TEST); // enable depth-testing
	glDepthFunc(GL_LESS); // depth-testing interprets a smaller value as "closer"
	glEnable(GL_CULL_FACE); // cull face
	glCullFace(GL_BACK); // cull back face
	glFrontFace(GL_CCW); // GL_CCW for counter clock-wise

	glEnable(GL_FRAMEBUFFER_SRGB);
}

void initObjects() {
	///nanosuit.LoadModel("objects/nanosuit/nanosuit.obj");
	///ground.LoadModel("objects/ground/ground.obj");
	lightCube.LoadModel("objects/cube/cube.obj");
	screenQuad.LoadModel("objects/quad/quad.obj");
	vest.LoadModel("objects/vest/proiect_pgf2.obj");
	ozn.LoadModel("objects/ozn/UFO2.obj");
	sheep.LoadModel("objects/sheep/sheep.obj");

	
}
void initSkyBox() {
	std::vector<const GLchar*> faces;
	faces.push_back("skybox/right.tga");
	faces.push_back("skybox/left.tga");
	faces.push_back("skybox/top.tga");
	faces.push_back("skybox/bottom.tga");
	faces.push_back("skybox/back.tga");
	faces.push_back("skybox/front.tga");
	mySkyBox.Load(faces);
}
void initShaders() {
	myCustomShader.loadShader("shaders/shaderStart.vert", "shaders/shaderStart.frag");
	myCustomShader.useShaderProgram();
	lightShader.loadShader("shaders/lightCube.vert", "shaders/lightCube.frag");
	lightShader.useShaderProgram();
	screenQuadShader.loadShader("shaders/screenQuad.vert", "shaders/screenQuad.frag");
	screenQuadShader.useShaderProgram();
	skyboxShader.loadShader("shaders/skyboxShader.vert", "shaders/skyboxShader.frag");
	skyboxShader.useShaderProgram();
	depthMapShader.loadShader("shaders/depthMap.vert", "shaders/depthMap.frag");
	depthMapShader.useShaderProgram();
}

void initUniforms() {
	myCustomShader.useShaderProgram();

	model = glm::mat4(1.0f);
	modelLoc = glGetUniformLocation(myCustomShader.shaderProgram, "model");
	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

	view = myCamera.getViewMatrix();
	viewLoc = glGetUniformLocation(myCustomShader.shaderProgram, "view");
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
	
	normalMatrix = glm::mat3(glm::inverseTranspose(view*model));
	normalMatrixLoc = glGetUniformLocation(myCustomShader.shaderProgram, "normalMatrix");
	glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));
	
	projection = glm::perspective(glm::radians(45.0f), (float)retina_width / (float)retina_height, 0.1f, 2000.0f);
	projectionLoc = glGetUniformLocation(myCustomShader.shaderProgram, "projection");
	glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

	//set the light direction (direction towards the light)
	lightDir = glm::vec3(0.0f, 150.0f, 150.0f);
	lightRotation = glm::rotate(glm::mat4(1.0f), glm::radians(lightAngle), glm::vec3(0.0f, 1.0f, 0.0f));
	lightDirLoc = glGetUniformLocation(myCustomShader.shaderProgram, "lightDir");	
	glUniform3fv(lightDirLoc, 1, glm::value_ptr(glm::inverseTranspose(glm::mat3(view * lightRotation)) * lightDir));

	//set light color
	lightColor = glm::vec3(1.0f, 1.0f, 1.0f); //white light
	lightColorLoc = glGetUniformLocation(myCustomShader.shaderProgram, "lightColor");
	glUniform3fv(lightColorLoc, 1, glm::value_ptr(lightColor));

	lightShader.useShaderProgram();
	glUniformMatrix4fv(glGetUniformLocation(lightShader.shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
}

void initFBO() {
	glGenFramebuffers(1, &shadowMapFBO);
	//create depth texture for FBO
	glGenTextures(1, &depthMapTexture);
	glBindTexture(GL_TEXTURE_2D, depthMapTexture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT,
		SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

	//attach texture to FBO
	glBindFramebuffer(GL_FRAMEBUFFER, shadowMapFBO);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMapTexture, 0);

	glDrawBuffer(GL_NONE);
	glReadBuffer(GL_NONE);

	glBindFramebuffer(GL_FRAMEBUFFER, 0);

}

glm::mat4 computeLightSpaceTrMatrix() {
	glm::mat4 lightView = glm::lookAt(lightDir, glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	const GLfloat near_plane = 0.1f, far_plane = 600.0f;
	glm::mat4 lightProjection = glm::ortho(-600.0f, 600.0f, -600.0f, 600.0f, near_plane, far_plane);
	glm::mat4 lightSpaceTrMatrix = lightProjection * lightView;

	return lightSpaceTrMatrix;
}
void updateOznMovement() {
	static bool OznMovingRight = true; // Direcția mișcării inițială
	static float originalSheepYPosition = SheepYPosition; // Poziția inițială a oii

	if (OznOn && SheepOn) {
		// Mișcarea OZN-ului și a oii în sincron
		if (OznMovingRight) {
			OznXPosition += 0.35f; // Viteza mișcării OZN-ului
			SheepXPosition += 0.35f; // Mișcarea simultană a oii
			if (OznXPosition >= 150.0f) { // Limită de mișcare dreapta
				OznMovingRight = false;
			}
		}
		else {
			OznXPosition -= 0.35f;
			SheepXPosition -= 0.35f;
			if (OznXPosition <= -150.0f) { // Limită de mișcare stânga
				OznMovingRight = true;
			}
		}
	}
	else {
		// Mișcare separată când OZN sau oaia sunt oprite
		if (OznXPosition != 0.0f) {
			OznXPosition = 0.0f; // Resetare OZN
		}
		if (SheepXPosition != 0.0f) {
			SheepXPosition = 0.0f; // Resetare oaie
		}
	}

	if (isResettingOzn) {
		// Mișcarea lină a OZN-ului înapoi la poziția inițială pe axa X
		float targetX = 0.0f; // Poziția inițială pe axa X a OZN-ului
		float targetY = 200.0f; // Poziția inițială pe axa Y a OZN-ului
		float targetZ = -50.0f; // Poziția inițială pe axa Z a OZN-ului

		// Mișcare lină a OZN-ului pe fiecare axă
		if (OznXPosition < targetX) {
			OznXPosition += resetOznSpeed;
		}
		else if (OznXPosition > targetX) {
			OznXPosition -= resetOznSpeed;
		}

		if (OznYPosition < targetY) {
			OznYPosition += resetOznSpeed;
		}
		else if (OznYPosition > targetY) {
			OznYPosition -= resetOznSpeed;
		}

		if (OznZPosition < targetZ) {
			OznZPosition += resetOznSpeed;
		}
		else if (OznZPosition > targetZ) {
			OznZPosition -= resetOznSpeed;
		}

		// Dacă OZN-ul a ajuns la poziția inițială pe toate axele, oprim animația
		if (OznXPosition == targetX && OznYPosition == targetY && OznZPosition == targetZ) {
			isResettingOzn = false;  // OZN-ul a ajuns la poziția sa inițială
		}
	}
}


void updateSheepMovement() {
	static bool isJumping = false;  // Urmărește dacă oaia este în salt
	static bool justStartedJump = false; // Urmărește dacă saltul tocmai a fost inițiat
	static float jumpHeight = 0.0f; // Urmărește înălțimea curentă a saltului
	static const float jumpSpeed = 0.4f;  // Viteza saltului (poți ajusta)
	static const float maxJumpHeight = 175.0f;  // Înălțimea maximă a saltului
	static const float groundLevel = 25.0f;   // Nivelul solului (poziția inițială Y)

	if (SheepOn) {
		if (!isJumping && !justStartedJump) {
			// Dacă oaia este activă și nu este deja în salt, inițiem saltul
			isJumping = true;
			justStartedJump = true;  // Marcați că saltul a fost inițiat
			SheepYPosition = groundLevel; // Asigură-te că începe de la nivelul solului
			std::cout << "Sheep started jumping from ground level: " << SheepYPosition << std::endl;
		}

		if (isJumping) {
			// Salt în sus
			SheepYPosition += jumpSpeed;
			if (SheepYPosition >= maxJumpHeight) {  // Când se ajunge la înălțimea maximă
				isJumping = false;  // Începe căderea
				std::cout << "Sheep reached max height: " << SheepYPosition << std::endl;
			}
		}
		else {
			// Cădere în jos
			SheepYPosition -= jumpSpeed;
			if (SheepYPosition <= groundLevel) {  // Când ajunge la sol
				SheepYPosition = groundLevel;  // Resetăm la nivelul solului
				justStartedJump = false; // Resetăm starea de inițiere a saltului
				std::cout << "Sheep landed: " << SheepYPosition << std::endl;
			}
		}
	}
	else if (SheepReleased) {
		// Dacă oaia a fost eliberată pe scenă
		SheepXPosition = 10.0f;  // Plasăm oaia într-o poziție aleatorie pe axa X
		SheepZPosition = -50.0f; // Plasăm oaia pe axa Z
		SheepYPosition = 25.0f;  // Poziția inițială pe verticală
		SheepReleased = false;   // Resetăm variabila pentru a nu o elibera din nou
		std::cout << "Sheep released at: (" << SheepXPosition << ", " << SheepYPosition << ", " << SheepZPosition << ")\n";
	}
	else {
		// Dacă Sheep este oprit, resetăm poziția la nivelul solului
		if (SheepYPosition != groundLevel) {
			SheepYPosition = groundLevel;
			std::cout << "Sheep reset to ground level: " << SheepYPosition << std::endl;
		}
	}
	if (isResettingSheep) {
		// Coborârea lină a oii până la poziția inițială pe axa Y
		float targetY = 25.0f; // Poziția inițială pe axa Y a oii

		// Coborârea oii
		if (SheepYPosition > targetY) {
			SheepYPosition -= resetSheepSpeed;
		}

		// Dacă oaia a ajuns la poziția inițială, oprim animația
		if (SheepYPosition <= targetY) {
			SheepYPosition = targetY;
			isResettingSheep = false;  // Oaia a ajuns la poziția sa inițială
		}
	}
}




void drawObjects(gps::Shader shader, bool depthPass) {
		
	shader.useShaderProgram();
	
	model = glm::rotate(glm::mat4(1.0f), glm::radians(angleY), glm::vec3(0.0f, 1.0f, 0.0f));
	glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(model));

	// do not send the normal matrix if we are rendering in the depth map
	if (!depthPass) {
		normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
		glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));
	}


	model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -1.0f, 0.0f));
	model = glm::scale(model, glm::vec3(0.5f));
	glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(model));

	VestModel = glm::mat4(1.0f);

	VestModel = glm::scale(VestModel, glm::vec3(25.0f, 25.0f, 25.0f));
	glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(VestModel));


	vest.Draw(shader);

	OznModel = glm::mat4(1.0f);

	OznModel = glm::translate(OznModel, glm::vec3(OznXPosition, OznYPosition, OznZPosition));
	OznModel = glm::scale(OznModel, glm::vec3(5.0f, 5.0f, 5.0f));
	glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(OznModel));



	ozn.Draw(shader);


	SheepModel = glm::mat4(1.0f);

	SheepModel = glm::translate(SheepModel, glm::vec3(SheepXPosition, SheepYPosition, SheepZPosition));
	SheepModel = glm::scale(SheepModel, glm::vec3(0.3f, 0.3f, 0.3f));
	SheepModel = glm::rotate(SheepModel, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(SheepModel));



	sheep.Draw(shader);


	// do not send the normal matrix if we are rendering in the depth map
	if (!depthPass) {
		normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
		glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));
	}

	///ground.Draw(shader);	
}

void renderScene() {

	// depth maps creation pass
	//TODO - Send the light-space transformation matrix to the depth map creation shader and
	//		 render the scene in the depth map
	updateOznMovement();
	updateSheepMovement();
	if (myCamera.cameraPosition.y < 20.0f)
		myCamera.cameraPosition.y = 20.0f;
		

	depthMapShader.useShaderProgram();
	glUniformMatrix4fv(glGetUniformLocation(depthMapShader.shaderProgram, "lightSpaceTrMatrix"),
		1,
		GL_FALSE,
		glm::value_ptr(computeLightSpaceTrMatrix()));
	glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
	glBindFramebuffer(GL_FRAMEBUFFER, shadowMapFBO);
	glClear(GL_DEPTH_BUFFER_BIT);

	drawObjects(depthMapShader, true);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	// render depth map on screen - toggled with the M key

	if (showDepthMap) {
		glViewport(0, 0, retina_width, retina_height);

		glClear(GL_COLOR_BUFFER_BIT);

		screenQuadShader.useShaderProgram();

		//bind the depth map
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, depthMapTexture);
		glUniform1i(glGetUniformLocation(screenQuadShader.shaderProgram, "depthMap"), 0);

		glDisable(GL_DEPTH_TEST);
		screenQuad.Draw(screenQuadShader);
		glEnable(GL_DEPTH_TEST);
	}
	else {

		// final scene rendering pass (with shadows)

		glViewport(0, 0, retina_width, retina_height);

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		myCustomShader.useShaderProgram();

		view = myCamera.getViewMatrix();
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

		lightRotation = glm::rotate(glm::mat4(1.0f), glm::radians(lightAngle), glm::vec3(0.0f, 1.0f, 0.0f));
		glUniform3fv(lightDirLoc, 1, glm::value_ptr(glm::inverseTranspose(glm::mat3(view * lightRotation)) * lightDir));

		//bind the shadow map
		glActiveTexture(GL_TEXTURE3);
		glBindTexture(GL_TEXTURE_2D, depthMapTexture);
		glUniform1i(glGetUniformLocation(myCustomShader.shaderProgram, "shadowMap"), 3);

		glUniformMatrix4fv(glGetUniformLocation(myCustomShader.shaderProgram, "lightSpaceTrMatrix"),
			1,
			GL_FALSE,
			glm::value_ptr(computeLightSpaceTrMatrix()));

		drawObjects(myCustomShader, false);

		//draw a white cube around the light

		lightShader.useShaderProgram();

		// Bind shadow map texture
		glActiveTexture(GL_TEXTURE3);
		glBindTexture(GL_TEXTURE_2D, depthMapTexture);
		glUniform1i(glGetUniformLocation(lightShader.shaderProgram, "shadowMap"), 3);

		mySkyBox.Draw(skyboxShader, view, projection);
	}
}

void cleanup() {
	glDeleteTextures(1,& depthMapTexture);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glDeleteFramebuffers(1, &shadowMapFBO);
	glfwDestroyWindow(glWindow);
	//close GL context and any other GLFW resources
	glfwTerminate();
}

int main(int argc, const char * argv[]) {

	if (!initOpenGLWindow()) {
		glfwTerminate();
		return 1;
	}

	initOpenGLState();
	initObjects();
	initShaders();
	initUniforms();
	initFBO();
	initSkyBox();

	glCheckError();

	while (!glfwWindowShouldClose(glWindow)) {
		processMovement();
		renderScene();		

		glfwPollEvents();
		glfwSwapBuffers(glWindow);
		///printf("%f %f %f \n", myCamera.cameraPosition.x, myCamera.cameraPosition.y, myCamera.cameraPosition.z);
	}

	cleanup();

	return 0;
}
