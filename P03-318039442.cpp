//práctica 3: Modelado Geométrico y Cámara Sintética.
#include <stdio.h>
#include <string.h>
#include<cmath>
#include<vector>
#include <glew.h>
#include <glfw3.h>
//glm
#include<glm.hpp>
#include<gtc\matrix_transform.hpp>
#include<gtc\type_ptr.hpp>
#include <gtc\random.hpp>
//clases para dar orden y limpieza al còdigo
#include"Mesh.h"
#include"Shader.h"
#include"Sphere.h"
#include"Window.h"
#include"Camera.h"
//tecla E: Rotar sobre el eje X
//tecla R: Rotar sobre el eje Y
//tecla T: Rotar sobre el eje Z

using std::vector;

//Dimensiones de la ventana
const float toRadians = 3.14159265f/180.0; //grados a radianes
const float PI = 3.14159265f;
GLfloat deltaTime = 0.0f;
GLfloat lastTime = 0.0f;
static double limitFPS = 1.0 / 60.0;
Camera camera;
Window mainWindow;
vector<Mesh*> meshList;
vector<Shader>shaderList;
//Vertex Shader
static const char* vShader = "shaders/shader.vert";
static const char* fShader = "shaders/shader.frag";
static const char* vShaderColor = "shaders/shadercolor.vert";
Sphere sp = Sphere(1.0, 20, 20); //recibe radio, slices, stacks




void CrearCubo()
{
	unsigned int cubo_indices[] = {
		// front
		0, 1, 2,
		2, 3, 0,
		// right
		1, 5, 6,
		6, 2, 1,
		// back
		7, 6, 5,
		5, 4, 7,
		// left
		4, 0, 3,
		3, 7, 4,
		// bottom
		4, 5, 1,
		1, 0, 4,
		// top
		3, 2, 6,
		6, 7, 3
	};

	GLfloat cubo_vertices[] = {
		// front
		-0.5f, -0.5f,  0.5f,
		0.5f, -0.5f,  0.5f,
		0.5f,  0.5f,  0.5f,
		-0.5f,  0.5f,  0.5f,
		// back
		-0.5f, -0.5f, -0.5f,
		0.5f, -0.5f, -0.5f,
		0.5f,  0.5f, -0.5f,
		-0.5f,  0.5f, -0.5f
	};
	Mesh* cubo = new Mesh();
	cubo->CreateMesh(cubo_vertices, cubo_indices, 24, 36);
	meshList.push_back(cubo);
}

// Pirámide triangular regular
void CrearPiramideTriangular()
{
	unsigned int indices_piramide_triangular[] = {
			0,1,2,
			1,3,2,
			3,0,2,
			1,0,3

	};
	GLfloat vertices_piramide_triangular[] = {
		-0.5f, -0.5f,0.0f,	//0
		0.5f,-0.5f,0.0f,	//1
		0.0f,0.5f, -0.25f,	//2
		0.0f,-0.5f,-0.5f,	//3

	};
	Mesh* piramidet = new Mesh();
	piramidet->CreateMesh(vertices_piramide_triangular, indices_piramide_triangular, 12, 12);
	meshList.push_back(piramidet);

}


//función para crear pirámide cuadrangular unitaria
void CrearPiramideCuadrangular()
{
	unsigned int piramidecuadrangular_indices[] = {
		0,3,4,//frontal
		3,2,4,//izquierda
		2,1,4,//trasera
		1,0,4,//derecha
		0,1,2,//abajo1
		0,2,3//abajo2

	};
	GLfloat piramidecuadrangular_vertices[] = {
		0.5f,-0.5f,0.5f,
		0.5f,-0.5f,-0.5f,
		-0.5f,-0.5f,-0.5f,
		-0.5f,-0.5f,0.5f,
		0.0f,0.5f,0.0f,
	};
	Mesh* piramidec = new Mesh();
	piramidec->CreateMesh(piramidecuadrangular_vertices, piramidecuadrangular_indices, 15, 18);
	meshList.push_back(piramidec);
}



/*
Crear cilindro, cono y esferas con arreglos dinámicos vector creados en el Semestre 2023 - 1 : por Sánchez Pérez Omar Alejandro
*/
void CrearCilindro(int res, float R) {

	//constantes utilizadas en los ciclos for
	int n, i;
	//cálculo del paso interno en la circunferencia y variables que almacenarán cada coordenada de cada vértice
	GLfloat dt = 2 * PI / res, x, z, y = -0.5f;

	vector<GLfloat> vertices;
	vector<unsigned int> indices;

	//ciclo for para crear los vértices de las paredes del cilindro
	for (n = 0; n <= (res); n++) {
		if (n != res) {
			x = R * cos((n)*dt);
			z = R * sin((n)*dt);
		}
		//caso para terminar el círculo
		else {
			x = R * cos((0)*dt);
			z = R * sin((0)*dt);
		}
		for (i = 0; i < 6; i++) {
			switch (i) {
			case 0:
				vertices.push_back(x);
				break;
			case 1:
				vertices.push_back(y);
				break;
			case 2:
				vertices.push_back(z);
				break;
			case 3:
				vertices.push_back(x);
				break;
			case 4:
				vertices.push_back(0.5);
				break;
			case 5:
				vertices.push_back(z);
				break;
			}
		}
	}

	//ciclo for para crear la circunferencia inferior
	for (n = 0; n <= (res); n++) {
		x = R * cos((n)*dt);
		z = R * sin((n)*dt);
		for (i = 0; i < 3; i++) {
			switch (i) {
			case 0:
				vertices.push_back(x);
				break;
			case 1:
				vertices.push_back(-0.5f);
				break;
			case 2:
				vertices.push_back(z);
				break;
			}
		}
	}

	//ciclo for para crear la circunferencia superior
	for (n = 0; n <= (res); n++) {
		x = R * cos((n)*dt);
		z = R * sin((n)*dt);
		for (i = 0; i < 3; i++) {
			switch (i) {
			case 0:
				vertices.push_back(x);
				break;
			case 1:
				vertices.push_back(0.5);
				break;
			case 2:
				vertices.push_back(z);
				break;
			}
		}
	}

	//Se generan los indices de los vértices
	for (i = 0; i < vertices.size(); i++) indices.push_back(i);

	//se genera el mesh del cilindro
	Mesh *cilindro = new Mesh();
	cilindro->CreateMeshGeometry(vertices, indices, vertices.size(), indices.size());
	meshList.push_back(cilindro);
}

//función para crear un cono
void CrearCono(int res,float R) {

	//constantes utilizadas en los ciclos for
	int n, i;
	//cálculo del paso interno en la circunferencia y variables que almacenarán cada coordenada de cada vértice
	GLfloat dt = 2 * PI / res, x, z, y = -0.5f;
	
	vector<GLfloat> vertices;
	vector<unsigned int> indices;

	//caso inicial para crear el cono
	vertices.push_back(0.0);
	vertices.push_back(0.5);
	vertices.push_back(0.0);
	
	//ciclo for para crear los vértices de la circunferencia del cono
	for (n = 0; n <= (res); n++) {
		x = R * cos((n)*dt);
		z = R * sin((n)*dt);
		for (i = 0; i < 3; i++) {
			switch (i) {
			case 0:
				vertices.push_back(x);
				break;
			case 1:
				vertices.push_back(y);
				break;
			case 2:
				vertices.push_back(z);
				break;
			}
		}
	}
	vertices.push_back(R * cos(0) * dt);
	vertices.push_back(-0.5);
	vertices.push_back(R * sin(0) * dt);


	for (i = 0; i < res+2; i++) indices.push_back(i);

	//se genera el mesh del cono
	Mesh *cono = new Mesh();
	cono->CreateMeshGeometry(vertices, indices, vertices.size(), res + 2);
	meshList.push_back(cono);
}



void CreateShaders()
{
	Shader *shader1 = new Shader();
	shader1->CreateFromFiles(vShader, fShader);
	shaderList.push_back(*shader1);

	Shader* shader2 = new Shader();
	shader2->CreateFromFiles(vShaderColor, fShader);
	shaderList.push_back(*shader2);
}

void DibujarCohete(GLuint uniformModel, glm::mat4 baseTransform, GLuint uniformColor)
{
	glm::mat4 model;
	glm::vec3 color;

	// ---- CUERPO
	model = baseTransform;
	color = glm::vec3(1.0f, 1.0f, 1.0f);
	glUniform3fv(uniformColor, 1, glm::value_ptr(color));
	model = glm::scale(model, glm::vec3(0.4f, 1.5f, 0.4f)); 
	glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
	meshList[2]->RenderMeshGeometry(); // cilindro

	// ---- NARIZ
	model = baseTransform;
	color = glm::vec3(1.0f, 0.0f, 0.0f);
	glUniform3fv(uniformColor, 1, glm::value_ptr(color));
	model = glm::translate(model, glm::vec3(0.0f, 1.02f, 0.0f));
	model = glm::scale(model, glm::vec3(0.2f, 0.6f, 0.2f));
	glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
	meshList[3]->RenderMeshGeometry(); // cono

	// ---- PROPULSOR
	model = baseTransform;
	color = glm::vec3(0.5f, 0.6f, 0.6f);
	glUniform3fv(uniformColor, 1, glm::value_ptr(color));
	model = glm::translate(model, glm::vec3(0.0f, -0.9f, 0.0f));
	model = glm::scale(model, glm::vec3(0.5f, 0.3f, 0.5f));
	glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
	meshList[0]->RenderMesh(); // cubo

	// ---- VENTANA
	model = baseTransform;
	color = glm::vec3(0.0f, 0.0f, 1.0f);
	glUniform3fv(uniformColor, 1, glm::value_ptr(color));
	model = glm::translate(model, glm::vec3(0.0f, 0.3f, 0.42f)); 
	model = glm::scale(model, glm::vec3(0.15f, 0.15f, 0.15f));
	glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
	sp.render(); // esfera

	// ---- ALETAS
	for (int i = 0; i < 4; i++)
	{
		float angulo = 90.0f * i; // las reparte cada 90 grados

		model = baseTransform;
		color = glm::vec3(1.0f, 0.6f, 0.1f);
		glUniform3fv(uniformColor, 1, glm::value_ptr(color));
		model = glm::rotate(model, glm::radians(angulo), glm::vec3(0.0f, 1.0f, 0.0f)); // gira alrededor del eje Y
		model = glm::translate(model, glm::vec3(0.0f, -1.0f, 0.5f)); // aleja del centro hacia afuera
		model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)); // acuesta la pirámide
		model = glm::scale(model, glm::vec3(0.3f, 0.5f, 0.3f));
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
		meshList[1]->RenderMesh(); // pirámide triangular
	}

	
		// Llamada a la función para dibujar el segundo cohete
}
void DibujarCohete2(GLuint uniformModel, glm::mat4 baseTransform2, GLuint uniformColor) {
	
	glm::mat4 model;
	glm::vec3 color;
		for (int i = 0; i < 2; i++)
		{
			float angulo = 180.0f * i; // las reparte cada 90 grados

			model = baseTransform2;
			color = glm::vec3(1.0f, 0.6f, 0.1f);
			glUniform3fv(uniformColor, 1, glm::value_ptr(color));
			model = glm::rotate(model, glm::radians(angulo), glm::vec3(1.0f, 0.0f, 0.0f)); // gira alrededor del eje Y
			model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.13f)); // aleja del centro hacia afuera
			model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)); // acuesta la pirámide
			model = glm::scale(model, glm::vec3(0.5f, 0.2f, 0.4f));
			glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
			meshList[4]->RenderMesh();
		}
}


int main()
{
	mainWindow = Window(800, 600);
	mainWindow.Initialise();
	//Cilindro y cono reciben resolución (slices, rebanadas) y Radio de circunferencia de la base y tapa

	CrearCubo();//índice 0 en MeshList
	CrearPiramideTriangular();//índice 1 en MeshList
	CrearCilindro(13, 1.0f);//índice 2 en MeshList
	CrearCono(25, 2.0f);//índice 3 en MeshList
	CrearPiramideCuadrangular();//índice 4 en MeshList
	CreateShaders();
	
	

	/*Cámara se usa el comando: glm::lookAt(vector de posición, vector de orientación, vector up));
	En la clase Camera se reciben 5 datos:
	glm::vec3 vector de posición,
	glm::vec3 vector up,
	GlFloat yaw rotación para girar hacia la derecha e izquierda
	GlFloat pitch rotación para inclinar hacia arriba y abajo
	GlFloat velocidad de desplazamiento,
	GlFloat velocidad de vuelta o de giro
	Se usa el Mouse y las teclas WASD y su posición inicial está en 0,0,1 y ve hacia 0,0,-1.
	*/

	camera = Camera(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), -60.0f, 0.0f, 0.3f, 0.3f);

	
	GLuint uniformProjection = 0;
	GLuint uniformModel = 0;
	GLuint uniformView = 0;
	GLuint uniformColor = 0;
	glm::mat4 projection = glm::perspective(glm::radians(60.0f)	,mainWindow.getBufferWidth() / mainWindow.getBufferHeight(), 0.1f, 100.0f);
	//glm::mat4 projection = glm::ortho(-1, 1, -1, 1, 1, 10);
	
	//Loop mientras no se cierra la ventana
	sp.init(); //inicializar esfera
	sp.load();//enviar la esfera al shader

	glm::mat4 model(1.0);//Inicializar matriz de Modelo 4x4

	glm::vec3 color = glm::vec3(0.0f,0.0f,0.0f); //inicializar Color para enviar a variable Uniform;

	while (!mainWindow.getShouldClose())
	{
		
		GLfloat now = glfwGetTime();
		deltaTime = now - lastTime;
		deltaTime += (now - lastTime) / limitFPS;
		lastTime = now;
		//Recibir eventos del usuario
		glfwPollEvents();
		//Cámara
		camera.keyControl(mainWindow.getsKeys(), deltaTime);
		camera.mouseControl(mainWindow.getXChange(), mainWindow.getYChange());

		//Limpiar la ventana
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); //Se agrega limpiar el buffer de profundidad
		shaderList[0].useShader();
		uniformModel = shaderList[0].getModelLocation();
		uniformProjection = shaderList[0].getProjectLocation();
		uniformView = shaderList[0].getViewLocation();
		uniformColor = shaderList[0].getColorLocation();
		// cuerpo de la nave
		model = glm::mat4(1.0);
		//Traslación inicial para posicionar en -Z a los objetos
		//model = glm::translate(model, glm::vec3(0.0f, 0.0f, -4.0f));
		//otras transformaciones para el objeto 
		//model = glm::scale(model, glm::vec3(0.5f,0.9f,0.5f));
		//model = glm::rotate(model, glm::radians(mainWindow.getrotax()), glm::vec3(1.0f, 0.0f, 0.0f));
		//model = glm::rotate(model, glm::radians(mainWindow.getrotay()), glm::vec3(0.0f, 1.0f, 0.0f));  //al presionar la tecla Y se rota sobre el eje y
		//model = glm::rotate(model, glm::radians(mainWindow.getrotaz()), glm::vec3(0.0f, 0.0f, 1.0f));
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));		
		//la línea de proyección solo se manda una vez a menos que en tiempo de ejecución
		//se programe cambio entre proyección ortogonal y perspectiva
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		glUniformMatrix4fv(uniformView, 1, GL_FALSE, glm::value_ptr(camera.calculateViewMatrix()));
		//color = glm::vec3(0.0f, 0.0f, 1.0f);
		//glUniform3fv(uniformColor, 1, glm::value_ptr(color)); //para cambiar el color del objetos
		//meshList[0]->RenderMesh(); //dibuja cubo, pirámide triangular y pirámide base cuadrangular
		// meshList[0]->RenderMeshGeometry(); //dibuja las figuras geométricas cilindro, cono
		//sp.render(); //dibuja esfera
		
		//ejercicio: Instanciar primitivas geométricas para recrear las figuras 2 y 3 de la práctica pasada en 3D,
		glm::mat4 baseTransform = glm::mat4(1.0);
		baseTransform = glm::translate(baseTransform, glm::vec3(0.0f, 0.0f, -6.0f)); // posición del cohete completo// para poder rotarlo con tus controles
		baseTransform = glm::rotate(baseTransform, glm::radians(mainWindow.getrotax()), glm::vec3(1.0f, 0.0f, 0.0f));
		baseTransform = glm::rotate(baseTransform, glm::radians(mainWindow.getrotay()), glm::vec3(0.0f, 1.0f, 0.0f));  
		baseTransform = glm::rotate(baseTransform, glm::radians(mainWindow.getrotaz()), glm::vec3(0.0f, 0.0f, 1.0f));
		DibujarCohete(uniformModel, baseTransform, uniformColor);

			glm::mat4 baseTransform2 = glm::mat4(1.0);
			baseTransform2 = glm::translate(baseTransform2, glm::vec3(2.0f, 0.0f, -6.0f)); // posición del segundo cohete
			baseTransform2 = glm::rotate(baseTransform2, glm::radians(mainWindow.getrotax()), glm::vec3(1.0f, 0.0f, 0.0f));
			baseTransform2 = glm::rotate(baseTransform2, glm::radians(mainWindow.getrotay()), glm::vec3(0.0f, 1.0f, 0.0f));
			baseTransform2 = glm::rotate(baseTransform2, glm::radians(mainWindow.getrotaz()), glm::vec3(0.0f, 0.0f, 1.0f));
			DibujarCohete2(uniformModel, baseTransform2, uniformColor);

			glm::mat4 baseTransform3 = glm::mat4(1.0);
			baseTransform3 = glm::translate(baseTransform3, glm::vec3(2.0f, 0.4f , -6.0f)); // posición del tercer cohete
			baseTransform3 = glm::rotate(baseTransform3, glm::radians(mainWindow.getrotax()), glm::vec3(1.0f, 0.0f, 0.0f));
			baseTransform3 = glm::rotate(baseTransform3, glm::radians(mainWindow.getrotay()), glm::vec3(0.0f, 1.0f, 0.0f));
			baseTransform3 = glm::rotate(baseTransform3, glm::radians(mainWindow.getrotaz()), glm::vec3(0.0f, 0.0f, 1.0f));
			DibujarCohete2(uniformModel, baseTransform3, uniformColor);

			glm::mat4 baseTransform4 = glm::mat4(1.0);
			baseTransform4 = glm::translate(baseTransform4, glm::vec3(2.4f, 0.2f, -6.0f)); // posición del cuarto cohete
			baseTransform4 = glm::rotate(baseTransform4, 90 * toRadians, glm::vec3(0.0f, 0.0f, 1.0f));
			baseTransform4 = glm::rotate(baseTransform4, glm::radians(mainWindow.getrotax()), glm::vec3(1.0f, 0.0f, 0.0f));
			baseTransform4 = glm::rotate(baseTransform4, glm::radians(mainWindow.getrotay()), glm::vec3(0.0f, 1.0f, 0.0f));
			baseTransform4 = glm::rotate(baseTransform4, glm::radians(mainWindow.getrotaz()), glm::vec3(0.0f, 0.0f, 1.0f));
			DibujarCohete2(uniformModel, baseTransform4, uniformColor);

			glm::mat4 baseTransform5 = glm::mat4(1.0);
			baseTransform5 = glm::translate(baseTransform5, glm::vec3(1.6f, 0.2f, -6.0f)); // posición del quinto cohete
			baseTransform5 = glm::rotate(baseTransform5, 90 * toRadians, glm::vec3(0.0f, 0.0f, 1.0f));
			baseTransform5 = glm::rotate(baseTransform5, glm::radians(mainWindow.getrotax()), glm::vec3(1.0f, 0.0f, 0.0f));
			baseTransform5 = glm::rotate(baseTransform5, glm::radians(mainWindow.getrotay()), glm::vec3(0.0f, 1.0f, 0.0f));
			baseTransform5 = glm::rotate(baseTransform5, glm::radians(mainWindow.getrotaz()), glm::vec3(0.0f, 0.0f, 1.0f));
			DibujarCohete2(uniformModel, baseTransform5, uniformColor);
		glUseProgram(0);
		mainWindow.swapBuffers();
	}
	return 0;
}

	
		