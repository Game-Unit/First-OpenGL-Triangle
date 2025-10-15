#include <stdio.h>
#include <string.h>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

// Window dimentions (GLint is a int spesificaly for OpenGL)
const GLint width = 800, hight = 600;

GLuint VAO, VBO, shader;

// Vertex Shader
static const char* vShader = "																	\n\
// openGL version being 3.3																		\n\
#version 330																					\n\
																								\n\
//says the that location is 0, its a input value and a vec3 type with the name pos				\n\
layout (location = 0) in vec3 pos;																\n\
																								\n\
// build in output variable for gl_Position														\n\
void main()																						\n\
{																								\n\
	// set the gl_Position so when vertex shader is done that is the value						\n\
	// can modify the valuse as shown by the * 0.4 witch in this case makes the shape smaller	\n\
	gl_Position = vec4(pos.x * 0.4, pos.y * 0.4, pos.z, 1.0);									\n\
}";


// Fragment shader
static const char* fShader = "																	\n\
#version 330																					\n\
																								\n\
// the output of a color name does not mater it will asume that the out is color				\n\
out vec4 color;																					\n\
																								\n\
// build in output variable for gl_Position														\n\
void main()																						\n\
{																								\n\
	// sets the color RGB in this case red														\n\
	color = vec4(1.0, 0.0, 0.0, 1.0);															\n\
}";

void CreateTryiangle()
{
	GLfloat vertices[] = {
		-1.0f, -1.0f, 0.0f,
		1.0f, -1.0f, 0.0f,
		0.0f, 1.0f, 0.0f
	};

	// creates VAO
	// (amount of arrys, id of VAO)
	// createing space on GPU menory for 1 vertex array and gives the id
	glGenVertexArrays(1, &VAO);
	// sets the VAO you are currently working on
	// any OpenGL funtions used that interact with vertex arrys, buffers and vertex buffer objecs (VBO) will will all take place in this Vertex Arry Object (VAO) defined by the id
	glBindVertexArray(VAO);
	// {

		// create buffer object to go into the VAO
		// (amound of buffers, the id of VBO)
		glGenBuffers(1, &VBO);
		// sets the buffer you are currently working on
		// (target to bind to, id of buffer to bind)
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		// {
			// connect buffer data (vertices just created) to the actual GL array buffer for this VBO
			// (target to bind to, size of data that is being passed in, the arry of vertices, draw type STATIC(are not going to be changeing these values so can move shape around but not the vertices) or DINAMIC(valuse can be changed but more compex) )
			glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	
			// (location of the atrebute we are createing this point for, size of valuses getting passed(x, y, z), value type, if you want to normalize value, amount of value in arry to skip, offset in arry)
			// 0 in the shader so in this case "pos"
			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
			// enables the useage ^---v
			glEnableVertexAttribArray(0);


		// undoes the binding

		// }
		// binds buffer to nothing 0
		glBindBuffer(GL_ARRAY_BUFFER, 0);

	// }
	// binds vertex array to nothing
	glBindVertexArray(0);
}

void AddShader(GLuint theProgram, const char* shaderCode, GLenum shaderType)
{
	// creates an empty shader of a specifyed type
	GLuint theShader = glCreateShader(shaderType);

	// where to store the code
	const GLchar* theCode[1];
	theCode[0] = shaderCode;

	GLint codeLength[1];
	codeLength[0] = strlen(shaderCode);

	// setup shader source
	// (the shader that the source code we will modify to the new code, amount of strings, the code, code lenght)
	glShaderSource(theShader, 1, theCode, codeLength);
	// comples the shader code
	glCompileShader(theShader);

	GLint result = 0;
	GLchar eLog[1024] = { 0 };

	// makes sure the program is linked properly
	// (the shader, withch bit of information we want(in this case the compile logs/status), where we want to put the result)
	glGetShaderiv(theShader, GL_COMPILE_STATUS, &result);
	if (!result)
	{
		glGetShaderInfoLog(theShader, sizeof(eLog), NULL, eLog);
		printf("Error compling the %d shader: '%s'\n", shaderType, eLog);
		return;
	}

	// attaches the progam to the shader
	glAttachShader(theProgram, theShader);
}

void CompileShaders()
{
	// creating the program
	shader = glCreateProgram();

	if (!shader)
	{
		printf("Error creating Shader program!\n");
		return;
	}

	AddShader(shader, vShader, GL_VERTEX_SHADER);
	AddShader(shader, fShader, GL_FRAGMENT_SHADER);

	GLint result = 0;
	GLchar eLog[1024] = { 0 };

	// links the shader
	// actualy creates create the executable on the GPU
	glLinkProgram(shader);
	// makes sure the program is linked properly
	// (the progam, withch bit of information we want(in this case it says if we are linked), where we want to put the result)
	glGetProgramiv(shader, GL_LINK_STATUS, &result);
	if (!result)
	{
		glGetProgramInfoLog(shader, sizeof(eLog), NULL, eLog);
		printf("Error linking program: '%s'\n", eLog);
		return;
	}

	// validates the program
	glValidateProgram(shader);
	// makes sure the program is linked properly
	// (the progam, withch bit of information we want(in this case if the progarm is validating), where we want to put the result)
	glGetProgramiv(shader, GL_VALIDATE_STATUS, &result);
	if (!result)
	{
		glGetProgramInfoLog(shader, sizeof(eLog), NULL, eLog);
		printf("Error validating program: '%s'\n", eLog);
		return;
	}
}

int main()
{
	// initalize GLFW
	if (!glfwInit())
	{
		printf("Faild to initalize GLFW!");
		glfwTerminate();
		return 1;
	}

	// Setup GLFW window properties
	// OpenGL version
	// major being the version before the decemal point (3).3
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	// minor being the version after the decemal point 3.(3)
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	// no backwords compatibilty no deprocated feachers
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	// allows forward combatibitly
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

	GLFWwindow* window = glfwCreateWindow(width, hight, "OpenGL Course App", NULL, NULL);
	if (!window)
	{
		printf("Window Creation Faild!");
		glfwTerminate();
		return 1;
	}

	// get buffer size information so not the size of the hole winodw only the viewing part of the window
	int bufferWidth, bufferHight;
	glfwGetFramebufferSize(window, &bufferWidth, &bufferHight);

	// set context for GLFW to use
	glfwMakeContextCurrent(window);

	// allow modern extention features(not nesesary but nice to have)
	glewExperimental = GL_TRUE;

	if (glewInit() != GLEW_OK)
	{
		printf("GLEW initalisation Faild!");
		// winow has now been created so we should now destroy the window before terminating it
		glfwDestroyWindow(window);
		glfwTerminate();
		return 1;
	}
	
	// setup viewport size
	glViewport(0, 0, bufferWidth, bufferHight);

	CreateTryiangle();
	CompileShaders();

	// loop until window closed
	while (!glfwWindowShouldClose(window))
	{
		// Get and handle user input events
		glfwPollEvents();

		// clear window
		glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		// grabs id of the shader after it was created and compild and puts it into the gloable id and tells the GPU to use the shader with that id
		glUseProgram(shader);
		// {
			// binds the VAO
			glBindVertexArray(VAO);
			// {
				// (type of shape it expexts, what part of the arry it starts, amount of points we want to draw)
				glDrawArrays(GL_TRIANGLES, 0, 3);
			// }
			glBindVertexArray(0);
		// }	
		// stops using that shader
		glUseProgram(0);

		glfwSwapBuffers(window);
	}
	glfwDestroyWindow(window);
	glfwTerminate();

}