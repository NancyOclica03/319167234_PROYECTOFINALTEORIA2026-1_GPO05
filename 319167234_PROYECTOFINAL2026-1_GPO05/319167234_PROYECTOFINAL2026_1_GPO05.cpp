// Librerías estándar
#include <iostream>
#include <cmath>

// Librerías de OpenGL
#include <GL/glew.h>
#include <GLFW/glfw3.h>

// Librería para cargar imágenes (texturas)
#include "stb_image.h"

// Librerías matemáticas de GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Librería adicional para cargar texturas
#include "SOIL2/SOIL2.h"

// Archivos propios del proyecto
#include "Shader.h"
#include "Camera.h"
#include "Model.h"

// Declaración de prototipos de funciones
void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode);
void MouseCallback(GLFWwindow* window, double xPos, double yPos);
void DoMovement();
void Animation();

// Dimensiones de la ventana
const GLuint WIDTH = 1200, HEIGHT = 1000;
int SCREEN_WIDTH, SCREEN_HEIGHT;

// Definición y configuración de la cámara
Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
GLfloat lastX = WIDTH / 2.0;
GLfloat lastY = HEIGHT / 2.0;
bool keys[1024];
bool firstMouse = true;

// Atributos de la luz
glm::vec3 lightPos(0.0f, 0.0f, 0.0f);
bool Noche;

// Posiciones de luces puntuales
glm::vec3 pointLightPositions[] = {
	// Luces para Acuario
	glm::vec3(4.17f,  2.62f,  1.3f),
	glm::vec3(9.43f,  2.62f,  1.3f),
	glm::vec3(4.17f,  2.62f, 10.13f),
	glm::vec3(9.43f,  2.62f, 10.13f),

	// Luces para Polar
	glm::vec3(-2.75f,  2.3f,  1.52f),
	glm::vec3(-8.2f,   2.3f,  1.52f),
	glm::vec3(-2.81f,  2.3f,  9.96f),
	glm::vec3(-8.25f,  2.3f,  9.96f),
};

// Ángulo inicial de rotación
float angle = glm::radians(45.0f);

// Datos de vértices para un cubo
float vertices[] = {
	-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	-0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

	-0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
	 0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
	-0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,

	-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
	-0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	-0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
	-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

	 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
	 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
	 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
	 0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

	 -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
	  0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
	  0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
	  0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
	 -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
	 -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,

	 -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
	  0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
	  0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
	  0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
	 -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
	 -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
};

//Animación Tiburon/Peces
float colaTiburon = 0.0f;
float tiburonZ = 0.0f;
float tiburonInicio = 0.0f;
float pez1Z = 0.0f;
float pez2Z = 0.0f;
float pez3Z = 0.0f;
float velocidad = 0.02f; 
bool playTiburon = false;  
float limiteZ = 5.0f;

// Animación Pinguino
bool animPingu = false;
float pinguZ_inicial = 7.5f;
float pinguZ = 7.5f;
float PinguX = 0.0f;
float PinguY = 0.8f;
float velocidadPingu = 0.005f;
float limitePZ = 3.7f;
float rotBalanceoPingu = 0.0f;
float velocidadBalanceo = 7.0f; 
float amplitudBalanceo = 15.0f;
float rotPinguino = 0.0f;
bool pinguGirado = false;

// Animación Peces Estanque
bool animPeces = false;
const int numPeces = 4;
float pezZ_inicial[numPeces] = { 0.0f, 0.0f, 0.0f, 0.0f };
float pezX = 0.0f;
float pezZ[numPeces] = { 0.0f, 0.0f, 0.0f, 0.0f };
float pezY[numPeces] = { 0.0f, 0.0f, 0.0f, 0.0f };
float velocidadPez = 0.009f;
float limiteZ_frente = 5.0f;
float limiteZ_atras = -5.0f; 
float amplitudSalto = 0.3f;   
float velocidadSalto = 4.0f;

// Animación Rejas
float rejaY = 0.0f;
float rejaY_max = 2.2f;
float velReja = 0.02f;
bool animRejas = false;
bool rejasArriba = false;
float scaleReja = 1.0f;
float scale_min = 0.3f;

//Variables para el control del tiempo entre fotogramas
GLfloat deltaTime = 0.0f;	
GLfloat lastFrame = 0.0f;  

int main()
{
	// Inicializa la librería GLFW (necesaria para crear la ventana y el contexto OpenGL)
	glfwInit();

	// Crea una ventana GLFW de tamaño 1200x1000 y título "Proyecto Final Zoologico"
	GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Proyecto Final Zoologico", nullptr, nullptr);

	// Verifica si la ventana se creó correctamente
	if (nullptr == window)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();

		return EXIT_FAILURE;
	}

	// Asocia la ventana al contexto actual de OpenGL
	glfwMakeContextCurrent(window);

	// Obtiene las dimensiones reales del framebuffer
	glfwGetFramebufferSize(window, &SCREEN_WIDTH, &SCREEN_HEIGHT);

	// Configura las funciones de callback
	glfwSetKeyCallback(window, KeyCallback);
	glfwSetCursorPosCallback(window, MouseCallback);

	// Indica a GLEW que use un enfoque moderno para obtener las funciones de OpenGL
	glewExperimental = GL_TRUE;

	// Inicializa GLEW para poder usar las funciones de OpenGL
	if (GLEW_OK != glewInit())
	{
		std::cout << "Failed to initialize GLEW" << std::endl;
		return EXIT_FAILURE;
	}

	// Define el tamaño del área de dibujo dentro de la ventana
	glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

	// Carga y compila los programas de shaders
	Shader lightingShader("Shader/lighting.vs", "Shader/lighting.frag");
	Shader lampShader("Shader/lamp.vs", "Shader/lamp.frag");

	// Modelos tiburon
	Model CuerpoTiburon((char*)"ModelosAcuario/Tiburon.obj");
	Model ColaTiburon((char*)"ModelosAcuario/TiburonCola.obj");
	Model PanzaTiburon((char*)"ModelosAcuario/TiburonPanza.obj");

	// Modelos Peces
	Model Pez1((char*)"ModelosAcuario/Pez1.obj");
	Model Pez2((char*)"ModelosAcuario/Pez2.obj");
	Model Pez3((char*)"ModelosAcuario/Pez3.obj");
	Model PezP1((char*)"ModelosPolar/PezP1.obj");
	Model PezP2((char*)"ModelosPolar/PezP2.obj");
	Model PezP3((char*)"ModelosPolar/PezP3.obj");
	Model PezP4((char*)"ModelosPolar/PezP4.obj");

	//Modelos Pinguino
	Model CuerpoPingu((char*)"ModeloPingu/cuerpoPingu.obj");
	Model PatasPingu((char*)"ModeloPingu/patasPingu.obj");

	// Modelos de la fachada (entrada principal y estructura)
	Model Arcos((char*)"ModelosFachada/Arcos.obj");
	Model Campana((char*)"ModelosFachada/Campana.obj");
	Model Faros((char*)"ModelosFachada/FarosF.obj");
	Model Letras((char*)"ModelosFachada/Letras.obj");
	Model ParedF1((char*)"ModelosFachada/ParedF1.obj");
	Model ParedF2((char*)"ModelosFachada/ParedF2.obj");
	Model ParedFA1((char*)"ModelosFachada/ParedFA1.obj");
	Model ParedFA2((char*)"ModelosFachada/ParedFA2.obj");
	Model ParedFA3((char*)"ModelosFachada/ParedFA3.obj");
	Model ParedFA4((char*)"ModelosFachada/ParedFA4.obj");
	Model ParedFA5((char*)"ModelosFachada/ParedFA5.obj");
	Model ParedLD((char*)"ModelosFachada/ParedLD.obj");
	Model ParedLF((char*)"ModelosFachada/ParedLF.obj");
	Model ParedLF1((char*)"ModelosFachada/ParedLF1.obj");
	Model ParedLI((char*)"ModelosFachada/ParedLI.obj");
	Model ParedT((char*)"ModelosFachada/ParedT.obj");
	Model PisoZoo((char*)"ModelosFachada/Piso.obj");
	Model PlataformaZ((char*)"ModelosFachada/PlataformaZ.obj");
	Model Reloj((char*)"ModelosFachada/Reloj.obj");
	Model ManecillaH((char*)"ModelosFachada/ManecillaHora.obj");
	Model ManecillaM((char*)"ModelosFachada/ManecillaMinuto.obj");
	Model Soportes((char*)"ModelosFachada/Soportes.obj");
	Model TechoF((char*)"ModelosFachada/TechoF.obj");
	Model TorreI((char*)"ModelosFachada/TorreI.obj");
	Model TorreS((char*)"ModelosFachada/TorreS.obj");
	Model Trabes((char*)"ModelosFachada/Trabes.obj");
	Model Rejas((char*)"ModelosFachada/Rejas.obj");

	/// Modelos del área del Acuario
	Model AguaA((char*)"ModelosAcuario/AguaA.obj");
	Model Algas((char*)"ModelosAcuario/Algas.obj");
	Model ArenaA((char*)"ModelosAcuario/ArenaA.obj");
	Model CartelT((char*)"ModelosFachada/CartelTiburon.obj");
	Model CartelinfoT((char*)"ModelosFachada/CartelinfoTiburon.obj");
	Model Coral((char*)"ModelosAcuario/Coral.obj");
	Model Hongo1((char*)"ModelosAcuario/Hongo1.obj");
	Model Hongo2((char*)"ModelosAcuario/Hongo2.obj");
	Model Hongo3((char*)"ModelosAcuario/Hongo3.obj");
	Model Hongo4((char*)"ModelosAcuario/Hongo4.obj");
	Model Hongo5((char*)"ModelosAcuario/Hongo5.obj");
	Model Hongo6((char*)"ModelosAcuario/Hongo6.obj");
	Model ParedA((char*)"ModelosAcuario/ParedA.obj");
	Model RocasA((char*)"ModelosAcuario/RocasA.obj");
	Model VidrioA((char*)"ModelosAcuario/VidrioA.obj");
	Model VidrioAF((char*)"ModelosAcuario/VidrioAF.obj");

	// Modelos del hábitat Polar
	Model AguaP((char*)"ModelosPolar/AguaP.obj");
	Model BarandalP((char*)"ModelosPolar/BarandalP.obj");
	Model CartelP((char*)"ModelosPolar/CartelP.obj");
	Model CartelInfoP((char*)"ModelosFachada/CartelInfoPinguino.obj");
	Model EstanqueP((char*)"ModelosPolar/EstanqueP.obj");
	Model Nieve((char*)"ModelosPolar/Nieve.obj");
	Model PlataformaP((char*)"ModelosPolar/PlataformaP.obj");

	// Se crean los identificadores para el VAO, VBO y EBO
	GLuint VBO, VAO, EBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	// Se enlaza el VAO 
	glBindVertexArray(VAO);

	// Se enlaza el VBO y se le asignan los datos del arreglo de vértices
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	// Atributo de los vértices
	// Atributo de posición 
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (GLvoid*)0);
	glEnableVertexAttribArray(0);

	// Atributo de normales 
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	//Conffiguración de shaders y texturas
	lightingShader.Use();
	glUniform1i(glGetUniformLocation(lightingShader.Program, "material.diffuse"), 0);
	glUniform1i(glGetUniformLocation(lightingShader.Program, "material.specular"), 1);

	// Matriz de proyección en perspectiva
	glm::mat4 projection = glm::perspective(camera.GetZoom(), (GLfloat)SCREEN_WIDTH / (GLfloat)SCREEN_HEIGHT, 0.1f, 100.0f);

	// Carga de texturas
	GLuint texTiburonPanza = SOIL_load_OGL_texture("ModelosAcuario/TiburonPanza.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texTiburon = SOIL_load_OGL_texture("ModelosAcuario/Tiburon.png", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texPez = SOIL_load_OGL_texture("ModelosAcuario/Pez.png", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texPingu = SOIL_load_OGL_texture("ModeloPingu/ColorTexturePinguin.png", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texAgua = SOIL_load_OGL_texture("Texturas/Agua.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texAlga = SOIL_load_OGL_texture("Texturas/Alga.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texArena = SOIL_load_OGL_texture("Texturas/Arena.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texCoral = SOIL_load_OGL_texture("Texturas/Coral.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texEstanque = SOIL_load_OGL_texture("Texturas/Estanque.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texHongo = SOIL_load_OGL_texture("Texturas/Hongo.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texLadrillo = SOIL_load_OGL_texture("Texturas/Ladrillo.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texMetalDorado = SOIL_load_OGL_texture("Texturas/Metal dorado.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texMetalNegro = SOIL_load_OGL_texture("Texturas/Metal negro.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texMetalVerde = SOIL_load_OGL_texture("Texturas/Metal verde.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texPiedra = SOIL_load_OGL_texture("Texturas/Piedra.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texPiso = SOIL_load_OGL_texture("Texturas/Piso.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texPlastico = SOIL_load_OGL_texture("Texturas/Plastico.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texVidrio = SOIL_load_OGL_texture("Texturas/Vidrio1.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
	GLuint texInfo = SOIL_load_OGL_texture("Texturas/Info.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);

	// Se activa la prueba de profundidad para que los objetos
	glEnable(GL_DEPTH_TEST);

	// Bucle principal
	while (!glfwWindowShouldClose(window)) // Mientras la ventana no se cierre
	{
		// Calcula deltaTime del cuadro actual
		GLfloat currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		// Procesa los eventos de entrada (teclado, ratón, etc.)
		glfwPollEvents();
		DoMovement();
		Animation();

		// Fondo dinámico día/noche
		if (Noche)
			glClearColor(0.05f, 0.05f, 0.2f, 1.0f); // Azul oscuro para noche
		else
			glClearColor(0.5f, 0.8f, 1.0f, 1.0f); // Azul claro para día

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glm::mat4 modelTemp = glm::mat4(1.0f);

		// Configuración de luces
		// Se usa el shader correspondiente para establecer los valores de iluminación.
		lightingShader.Use();

		// Se le indica al shader cuál unidad de textura  utilizar
		glUniform1i(glGetUniformLocation(lightingShader.Program, "diffuse"), 0);
		glUniform1i(glGetUniformLocation(lightingShader.Program, "specular"),1);

		// Posición de la cámara
		GLint viewPosLoc = glGetUniformLocation(lightingShader.Program, "viewPos");
		glUniform3f(viewPosLoc, camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);

		// Luz direccional
		if (Noche) {
			glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.direction"), -0.2f, -1.0f, -0.3f);
			glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.ambient"), 0.2f, 0.2f, 0.3f);
			glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.diffuse"), 0.3f, 0.3f, 0.4f);
			glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.specular"), 0.5f, 0.5f, 0.7f);
		}
		else { // día
			glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.direction"), -0.2f, -1.0f, -0.3f);
			glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.ambient"), 0.6f, 0.6f, 0.6f);
			glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.diffuse"), 1.0f, 1.0f, 0.9f);
			glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.specular"), 1.0f, 1.0f, 0.9f);
		}

		// Luces de area del Acuario (Azul)
		// Luz Puntual 1
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].position"), pointLightPositions[0].x, pointLightPositions[0].y, pointLightPositions[0].z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].ambient"), 0.05f, 0.05f, 0.8f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].diffuse"), 0.2f, 0.2f, 6.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].specular"), 0.0f, 0.0f, 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[0].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[0].linear"), 0.25f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[0].quadratic"), 0.25f);

		// Luz Puntual 2
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[1].position"), pointLightPositions[1].x, pointLightPositions[1].y, pointLightPositions[1].z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[1].ambient"), 0.05f, 0.05f, 0.8f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[1].diffuse"), 0.0f, 0.0f, 1.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[1].specular"), 0.2f, 0.2f, 6.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[1].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[1].linear"), 0.25f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[1].quadratic"), 0.25f);

		// Luz Puntual 3
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[2].position"), pointLightPositions[2].x, pointLightPositions[2].y, pointLightPositions[2].z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[2].ambient"), 0.05f, 0.05f, 0.8f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[2].diffuse"), 0.0f, 0.0f, 1.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[2].specular"), 0.2f, 0.2f, 6.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[2].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[2].linear"), 0.25f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[2].quadratic"), 0.25f);

		// Luz Puntual 4
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[3].position"), pointLightPositions[3].x, pointLightPositions[3].y, pointLightPositions[3].z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[3].ambient"), 0.05f, 0.05f, 0.8f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[3].diffuse"), 0.0f, 0.0f, 1.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[3].specular"), 0.2f, 0.2f, 6.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[3].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[3].linear"), 0.25f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[3].quadratic"), 0.25f);

		// Luces del area de Polar (Blanca)
		// Luz Puntual 1
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[4].position"), pointLightPositions[4].x, pointLightPositions[4].y, pointLightPositions[4].z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[4].ambient"), 0.05f, 0.05f, 0.8f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[4].diffuse"), 1.0f, 1.0f, 1.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[4].specular"), 0.2f, 0.2f, 6.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[4].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[4].linear"), 0.25f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[4].quadratic"), 0.25f);

		// Luz Puntual 2
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[5].position"), pointLightPositions[5].x, pointLightPositions[5].y, pointLightPositions[5].z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[5].ambient"), 0.05f, 0.05f, 0.8f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[5].diffuse"), 1.0f, 1.0f, 1.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[5].specular"), 0.2f, 0.2f, 6.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[5].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[5].linear"), 0.25f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[5].quadratic"), 0.25f);

		// Luz Puntual 3
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[6].position"), pointLightPositions[6].x, pointLightPositions[6].y, pointLightPositions[6].z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[6].ambient"), 0.05f, 0.05f, 0.8f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[6].diffuse"), 1.0f, 1.0f, 1.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[6].specular"), 0.2f, 0.2f, 6.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[6].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[6].linear"), 0.25f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[6].quadratic"), 0.25f);

		// Luz Puntual 4
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[7].position"), pointLightPositions[7].x, pointLightPositions[7].y, pointLightPositions[7].z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[7].ambient"), 0.05f, 0.05f, 0.8f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[7].diffuse"), 1.0f, 1.0f, 1.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[7].specular"), 0.2f, 0.2f, 6.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[7].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[7].linear"), 0.25f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[7].quadratic"), 0.25f);
		
		// Luz tipo linterna
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.position"), camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.direction"), camera.GetFront().x, camera.GetFront().y, camera.GetFront().z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.ambient"), 0.2f, 0.2f, 0.8f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.diffuse"), 0.2f, 0.2f, 0.8f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.specular"), 0.0f, 0.0f, 0.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.linear"), 0.3f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.quadratic"), 0.7f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.cutOff"), glm::cos(glm::radians(12.0f)));
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.outerCutOff"), glm::cos(glm::radians(18.0f)));

		// Propiedades del material
		glUniform1f(glGetUniformLocation(lightingShader.Program, "material.shininess"), 5.0f);

		// Matriz de vista: se genera con la posición y orientación de la cámara.
		glm::mat4 view;
		view = camera.GetViewMatrix();

		// Se obtienen las ubicaciones de las variables uniformes en el shader para las matrices de modelo, vista y proyección.
		GLint modelLoc = glGetUniformLocation(lightingShader.Program, "model");
		GLint viewLoc = glGetUniformLocation(lightingShader.Program, "view");
		GLint projLoc = glGetUniformLocation(lightingShader.Program, "projection");

		// Se envían las matrices de vista y proyección al shader.
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

		// Inicialización de la matriz modelo
		glm::mat4 model(1);
				
		glActiveTexture(GL_TEXTURE0);
		glUniform1i(glGetUniformLocation(lightingShader.Program, "material.difuse"), 0);
		lightingShader.setVec2("textureScale", glm::vec2(1.0, 1.0f)); // Resetea la escala de textura

		// TIBURON
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "transparency"), 0);
		glBindTexture(GL_TEXTURE_2D, texTiburon);

		// Cuerpo
		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(0.0f, 0.0f, tiburonZ));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		CuerpoTiburon.Draw(lightingShader);

		// Cola
		model = modelTemp;
		model = glm::translate(model, glm::vec3(0.0f, 0.0f, tiburonZ));
		model = glm::rotate(model, glm::radians(colaTiburon),glm::vec3(0.0f, 0.0f, 1.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		ColaTiburon.Draw(lightingShader);

		// Panza
		model = modelTemp;
		model = glm::translate(model, glm::vec3(0.0f, 0.0f, tiburonZ));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		PanzaTiburon.Draw(lightingShader);

		// PECES
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "transparency"), 0);
		glBindTexture(GL_TEXTURE_2D, texPez);

		// Pez1
		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(0.0f, 0.0f, pez1Z));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Pez1.Draw(lightingShader);

		// Pez2
		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(0.0f, 0.0f, pez2Z));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Pez2.Draw(lightingShader);

		// Pez3
		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(0.0f, 0.0f, pez3Z));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Pez3.Draw(lightingShader);

		// PINGUINO
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "transparency"), 0);
		glBindTexture(GL_TEXTURE_2D, texPingu);

		// Cuerpo
		model = glm::mat4(1);
		modelTemp = model = glm::translate(model, glm::vec3(-5.5f, 0.8f, pinguZ));
		modelTemp = model = glm::rotate(model, glm::radians(rotPinguino), glm::vec3(0.0f, 1.0f, 0.0f));
		modelTemp = model = glm::rotate(model, glm::radians(rotBalanceoPingu), glm::vec3(1.0f, 0.0f, 0.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		CuerpoPingu.Draw(lightingShader);

		// Patas
		model = modelTemp;
		model = glm::translate(model, glm::vec3(0.0f, -0.2f, 0.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		PatasPingu.Draw(lightingShader);

		// PECES ESTANQUE
		Model* pecesPingu[4] = { &PezP1, &PezP2, &PezP3, &PezP4 };

		for (int i = 0; i < numPeces; i++)
		{
			model = glm::mat4(1);

			// Primero cargar posición
			model = glm::translate(model, glm::vec3(pezX, pezY[i], pezZ[i]));
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, texPez);
			glUniform1i(glGetUniformLocation(lightingShader.Program, "material.diffuse"), 0);
			pecesPingu[i]->Draw(lightingShader);
		}
		
		// REJAS
		model = glm::mat4(1.0f);
		// posición base + desplazamiento hacia arriba
		model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f) + glm::vec3(0.0f, rejaY, 0.0f));
		model = glm::scale(model, glm::vec3(1.0f, scaleReja, 1.0f));  // solo más baja
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glBindTexture(GL_TEXTURE_2D, texMetalVerde);
		Rejas.Draw(lightingShader);

		// Se activa el shader de iluminación para aplicar las propiedades de luz y textura
		lightingShader.Use();
		glUniform1i(glGetUniformLocation(lightingShader.Program, "material.diffuse"), 0);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "material.shininess"), 5.0f);

		// Función para dibujar un modelo con una textura específica
		auto drawModelWithTexture = [&](Model& model, GLuint texture, glm::vec3 position = glm::vec3(0.0f), glm::vec3 scale = glm::vec3(1.0f)) {
			glm::mat4 modelMat = glm::mat4(1.0f);
			modelMat = glm::translate(modelMat, position);
			modelMat = glm::scale(modelMat, scale);
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelMat));

			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, texture);
			glUniform1i(glGetUniformLocation(lightingShader.Program, "material.diffuse"), 0);

			model.Draw(lightingShader);
			};

		// Renderizado de los modelos con sus texturas correspondientes
		drawModelWithTexture(Algas, texAlga); // Algas

		// Arena
		glBindTexture(GL_TEXTURE_2D, texArena);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); // Repetir textura horizontalmente
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT); // Repetir textura verticalmente
		lightingShader.setVec2("textureScale", glm::vec2(3.0, 3.0f)); // Escala del patrón de textura
		drawModelWithTexture(ArenaA, texArena);

		drawModelWithTexture(Coral, texCoral); // Coral

		// Estanque
		drawModelWithTexture(ParedA, texEstanque);
		glBindTexture(GL_TEXTURE_2D, texEstanque);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		drawModelWithTexture(ParedA, texEstanque);

		// Hongo
		drawModelWithTexture(Hongo1, texHongo);
		drawModelWithTexture(Hongo2, texHongo);
		drawModelWithTexture(Hongo3, texHongo);
		drawModelWithTexture(Hongo4, texHongo);
		drawModelWithTexture(Hongo5, texHongo);
		drawModelWithTexture(Hongo6, texHongo);

		// Info Carteles
		drawModelWithTexture(CartelinfoT, texInfo);
		drawModelWithTexture(CartelInfoP, texInfo);

		// Ladrillo (paredes, techo, torre, trabes normales, etc.)
		glBindTexture(GL_TEXTURE_2D, texLadrillo);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

		lightingShader.setVec2("textureScale", glm::vec2(4.0f, 4.0f));
		drawModelWithTexture(ParedF2, texLadrillo);

		lightingShader.setVec2("textureScale", glm::vec2(3.0f, 3.0f));
		drawModelWithTexture(TechoF, texLadrillo);

		lightingShader.setVec2("textureScale", glm::vec2(1.0f, 1.0f));
		drawModelWithTexture(Trabes, texLadrillo);

		lightingShader.setVec2("textureScale", glm::vec2(4.0f, 4.0f));
		drawModelWithTexture(ParedLD, texLadrillo);
		drawModelWithTexture(ParedLI, texLadrillo);

		lightingShader.setVec2("textureScale", glm::vec2(7.0f, 7.0f));
		drawModelWithTexture(ParedT, texLadrillo);

		lightingShader.setVec2("textureScale", glm::vec2(1.5f, 1.5f));
		drawModelWithTexture(ParedF1, texLadrillo);

		lightingShader.setVec2("textureScale", glm::vec2(2.0, 2.0f));
		drawModelWithTexture(ParedFA1, texLadrillo);

		lightingShader.setVec2("textureScale", glm::vec2(1.5f, 1.5f));
		drawModelWithTexture(ParedFA2, texLadrillo);

		lightingShader.setVec2("textureScale", glm::vec2(1.5f, 1.5f));
		drawModelWithTexture(ParedFA3, texLadrillo);

		lightingShader.setVec2("textureScale", glm::vec2(1.5f, 1.5f));
		drawModelWithTexture(ParedFA4, texLadrillo);

		lightingShader.setVec2("textureScale", glm::vec2(1.5f, 1.5f));
		drawModelWithTexture(ParedFA5, texLadrillo);

		lightingShader.setVec2("textureScale", glm::vec2(1.5f, 1.5f));
		drawModelWithTexture(ParedLF1, texLadrillo);

		lightingShader.setVec2("textureScale", glm::vec2(1.5f, 1.5f));
		drawModelWithTexture(ParedLF, texLadrillo);

		lightingShader.setVec2("textureScale", glm::vec2(2.0f, 2.0f));
		drawModelWithTexture(TorreI, texLadrillo);

		lightingShader.setVec2("textureScale", glm::vec2(2.0f, 2.0f));
		drawModelWithTexture(TorreS, texLadrillo);

		drawModelWithTexture(Campana, texMetalDorado); // Metal Dorado

		// Metal Negro
		drawModelWithTexture(Letras, texMetalNegro);
		drawModelWithTexture(Soportes, texMetalNegro);
		drawModelWithTexture(ManecillaH, texMetalNegro);
		drawModelWithTexture(ManecillaM, texMetalNegro);

		//Metal Verde
		drawModelWithTexture(BarandalP, texMetalVerde);
		drawModelWithTexture(Faros, texMetalVerde);
		drawModelWithTexture(CartelT, texMetalVerde);
		drawModelWithTexture(CartelP, texMetalVerde);

		// Piedra
		glBindTexture(GL_TEXTURE_2D, texPiedra);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		lightingShader.setVec2("textureScale", glm::vec2(1.5, 1.5f));
		drawModelWithTexture(Arcos, texPiedra);
		drawModelWithTexture(RocasA, texPiedra);
		drawModelWithTexture(PlataformaP, texPiedra);

		lightingShader.setVec2("textureScale", glm::vec2(1.5, 1.5f));
		drawModelWithTexture(PlataformaZ, texPiedra);
		drawModelWithTexture(EstanqueP, texPiedra);

		drawModelWithTexture(PisoZoo, texPiso); // Piso

		// Plastico
		drawModelWithTexture(Reloj, texPlastico);
		drawModelWithTexture(CartelInfoP, texPlastico);
		drawModelWithTexture(CartelinfoT, texPlastico);

		// Agua
		// Activar el blending para permitir transparencia
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glUniform1i(glGetUniformLocation(lightingShader.Program, "transparency"), 1); // Se activa la transparencia en el shader
		drawModelWithTexture(AguaA, texAgua);
		drawModelWithTexture(AguaP, texAgua);

		// Vidrio
		glUniform1f(glGetUniformLocation(lightingShader.Program, "alpha"), 0.5f);
		drawModelWithTexture(VidrioA, texVidrio);
		drawModelWithTexture(VidrioAF, texVidrio);

		// Desactivar blending una vez dibujado el vidrio
		glDisable(GL_BLEND);

		// Se libera el VAO
		glBindVertexArray(0);
	
		// Este VAO se usa para dibujar un cubo pequeño que representa la fuente de luz
		unsigned int lightVAO;
		glGenVertexArrays(1, &lightVAO);
		glBindVertexArray(lightVAO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);

		// Posición de los primeros 3 floats de cada vértice
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);

		// Desvincular VAO
		glBindVertexArray(0);

		// Activar el shader de la lámpara
		lampShader.Use();

		// Obtener las ubicaciones (locations) de las variables uniformes del shader
		modelLoc = glGetUniformLocation(lampShader.Program, "model");
		viewLoc = glGetUniformLocation(lampShader.Program, "view");
		projLoc = glGetUniformLocation(lampShader.Program, "projection");

		// Enviar las matrices de vista y proyección al shader
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
		
		//Dibujar cada lámpara
		for (GLuint i = 0; i < 8; i++) {
			model = glm::mat4(1);
			model = glm::translate(model, pointLightPositions[i]);
			model = glm::scale(model, glm::vec3(0.3f,0.5f,0.3f));
			model = glm::rotate(model, angle, glm::vec3(0.0f, 1.0f, 0.0f));
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glBindVertexArray(VAO);
			glDrawArrays(GL_TRIANGLES, 0, 36);
		}

		//Desenlazar el VAO después de dibujar
		glBindVertexArray(0);
		
		// Intercambiar los buffers de pantalla
		glfwSwapBuffers(window);
	}

	//Finalizar GLFW
	glfwTerminate();

	//Salida del programa
	return 0;
}

// Modificar las posiciones de la cámara según la entrada del usuario
void DoMovement()
{
	const float MAX_ROTATION = 10.0f;   // Límite positivo
	const float MIN_ROTATION = -10.0f;  // Límite negativo

	// Controles de la cámara
	if (keys[GLFW_KEY_W] || keys[GLFW_KEY_UP])
	{
		// Mueve la cámara hacia adelante
		camera.ProcessKeyboard(FORWARD, deltaTime);
	}

	if (keys[GLFW_KEY_S] || keys[GLFW_KEY_DOWN])
	{
		// Mueve la cámara hacia atrás
		camera.ProcessKeyboard(BACKWARD, deltaTime);
	}

	if (keys[GLFW_KEY_A] || keys[GLFW_KEY_LEFT])
	{
		// Mueve la cámara hacia la izquierda
		camera.ProcessKeyboard(LEFT, deltaTime);
	}

	if (keys[GLFW_KEY_D] || keys[GLFW_KEY_RIGHT])
	{
		// Mueve la cámara hacia la derecha
		camera.ProcessKeyboard(RIGHT, deltaTime);
	}
}

// Se llama cada vez que se presiona o se libera una tecla mediante GLFW
void KeyCallback(GLFWwindow *window, int key, int scancode, int action, int mode)
{
	if (GLFW_KEY_ESCAPE == key && GLFW_PRESS == action)
	{
		glfwSetWindowShouldClose(window, GL_TRUE);
	}

	if (key >= 0 && key < 1024)
	{
		if (action == GLFW_PRESS)
		{
			keys[key] = true;
		}
		else if (action == GLFW_RELEASE)
		{
			keys[key] = false;
		}
	}

	// Alternar modo día/noche con barra espaciadora
	if (keys[GLFW_KEY_SPACE])
	{
		Noche = !Noche;
	}

	// Activar animación del tiburón con T
	if (key == GLFW_KEY_T && action == GLFW_PRESS)
	{
		playTiburon = !playTiburon;
		std::cout << "Animación tiburón: " << (playTiburon ? "ON" : "OFF") << std::endl;
	}

	// Activar animación del pinguino con P
	if (key == GLFW_KEY_P && action == GLFW_PRESS)
	{
		animPingu = !animPingu;
	}

	// Activar animación de los peces con O
	if (key == GLFW_KEY_O && action == GLFW_PRESS)
	{
		animPeces = !animPeces;
	}

	// Activar animación de las rejas con R
	if (key == GLFW_KEY_R && action == GLFW_PRESS)
	{
		animRejas = true;       
		rejasArriba = !rejasArriba;
	}
}

void Animation() {

	if (playTiburon) // Animación del tiburón y peces
	{
		const float velocidad = 0.005f;
		const float limiteZ = 4.0f;

		if (tiburonZ < limiteZ) tiburonZ += velocidad; // Avanza el tiburón
		if (pez1Z < limiteZ) pez1Z += velocidad; // Avanzan los peces
		if (pez2Z < limiteZ) pez2Z += velocidad;
		if (pez3Z < limiteZ) pez3Z += velocidad;

		if ((tiburonZ, pez1Z, pez2Z, pez3Z) >= limiteZ) // Reinicia la posición al llegar al límite
		{
			tiburonZ = tiburonInicio;
			pez1Z = tiburonInicio;
			pez2Z = tiburonInicio;
			pez3Z = tiburonInicio;
			playTiburon = false;
		}
	}

	if (animPingu) // Animación del pingüino
	{
		if (!pinguGirado)
		{
			if (rotPinguino < 90.0f)
			{
				rotPinguino += 2.0f; // Gira el pingüino
			}
			else
			{
				rotPinguino = 90.0f;
				pinguGirado = true;
			}
		}
		if (pinguGirado)
		{
			if (pinguZ > limitePZ)  // Avanza el pingüino hacia atrás
				pinguZ -= velocidadPingu;

			if (pinguZ <= limitePZ) // Reinicia la posición al llegar al límite
			{
				pinguGirado = false;
				animPingu = false;
				pinguZ = pinguZ_inicial;
				rotPinguino = 0.0f;
				rotBalanceoPingu = 0.0f;
			}
		}
		rotBalanceoPingu = sin(glfwGetTime() * velocidadBalanceo) * amplitudBalanceo; // Balanceo del pingüino
	}

	if (animPeces) // Animación de los peces del estanque
	{
		for (int i = 0; i < numPeces; i++)
		{
			pezY[i] = abs(sin(glfwGetTime() * velocidadSalto + i)) * amplitudSalto; // Salto vertical

			if (i < 2)
			{
				pezZ[i] += velocidadPez;    // Movimiento hacia adelante 

				if (pezZ[i] >= limiteZ_frente)
					pezZ[i] = pezZ_inicial[i];
			}
			else  
			{
				pezZ[i] -= velocidadPez;  // Movimiento hacia atrás

				if (pezZ[i] <= limiteZ_atras)
					pezZ[i] = pezZ_inicial[i];
			}
		}
	}

	if (animRejas) // Animación de las rejas
	{
		if (rejasArriba)
		{
			if (rejaY < rejaY_max) // Suben las rejas
			{
				rejaY += velReja; 
				scaleReja = 1.0f - (rejaY / rejaY_max) * (1.0f - scale_min); // Rejas escaladas
			}
			else
				animRejas = false;
		}
		else         
		{
			if (rejaY > 0.0f) // Bajan las rejas
			{
				rejaY -= velReja;
				scaleReja = 1.0f - (rejaY / rejaY_max) * (1.0f - scale_min); // Rejas escaladas
			}
			else
				animRejas = false;
		}
	}
}

//Función para el movimiento del mouse
void MouseCallback(GLFWwindow *window, double xPos, double yPos)
{
	if (firstMouse)
	{
		lastX = xPos;
		lastY = yPos;
		firstMouse = false;
	}

	GLfloat xOffset = xPos - lastX;
	GLfloat yOffset = lastY - yPos;

	lastX = xPos;
	lastY = yPos;

	camera.ProcessMouseMovement(xOffset, yOffset);
}