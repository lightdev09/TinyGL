#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include <iostream>

constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;


void frameBufferSizeCallback(GLFWwindow* window, int width, int height)
{
    glViewport(0,0,width,height);
}
void checkCompilation(unsigned int shader)
{   
    int success;
    char info[1024];
    glGetShaderiv(shader,GL_COMPILE_STATUS,&success);
    if (!success) {
        glGetShaderInfoLog(shader, 512, NULL, info);
        std::cerr<<"Failed t compile shader: " << info << "\n";
    }
}
float vertecies[] = {
     0.5f,  0.5f, 0.0f,  // top right
     0.5f, -0.5f, 0.0f,  // bottom right
    -0.5f, -0.5f, 0.0f,  // bottom left
    -0.5f,  0.5f, 0.0f   // top left 
};
unsigned int indices[] = {  // note that we start from 0!
    0, 1, 3,   // first triangle
    1, 2, 3    // second triangle
};  

const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0";

const char *fragmentShaderSurce = 
    "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
        "FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
    "}\0";

int main()
{
    if (!glfwInit()) {
        std::cerr<<"Unable to initialize glfw\n";
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "TinyGl", nullptr, nullptr);

    if (window == nullptr) {
        std::cerr<<"Unable to create GLFW window \n"; 
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr<<"Failed t initialize glad\n";
        return 1;
    }
    glViewport(0,0,WIDTH, HEIGHT);

    // generating buffer 
    // VBO 
    unsigned int VBO;
    glGenBuffers(1,&VBO);
     //VAO
    unsigned int VAO;
    glGenVertexArrays(1,&VAO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertecies),vertecies,GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
   
    // EBO 

    unsigned int EBO;
    glGenBuffers(1,&EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(indices), indices, GL_STATIC_DRAW);

    
    // Creating and compiling shaders
    //Vertex Shader
    unsigned int vShader;
    vShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vShader,1, &vertexShaderSource, nullptr);
    glCompileShader(vShader);
    checkCompilation(vShader);

    //Fragment Shader

    unsigned int fShader;
    fShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fShader,1,&fragmentShaderSurce,nullptr);
    glCompileShader(fShader);
    checkCompilation(fShader);

    //creating shader program

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram,vShader);
    glAttachShader(shaderProgram,fShader);
    glLinkProgram(shaderProgram);

    glUseProgram(shaderProgram);
    glDeleteShader(vShader);
    glDeleteShader(fShader);

    glEnableVertexAttribArray(0); 

    glfwSetFramebufferSizeCallback(window, frameBufferSizeCallback);  

    while (!glfwWindowShouldClose(window)) {
        glClearColor(1, 0.2, 1, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glBindVertexArray(VAO);
        // Draw the object
        glDrawElements(GL_TRIANGLES,6,GL_UNSIGNED_INT,0);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteProgram(shaderProgram);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteVertexArrays(1, &VAO);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}