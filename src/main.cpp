#include "shader.hpp"
#include "linear.hpp"
#include "rain.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

static const GLfloat vertices[] =
{
    // Position         // UV
    -0.5f,  0.5f, 0.0f, 0.0f, 0.0f, // Top left
     0.5f,  0.5f, 0.0f, 1.0f, 0.0f, // Top right
     0.5f, -0.5f, 0.0f, 1.0f, 1.0f, // Bottom right
    -0.5f, -0.5f, 0.0f, 0.0f, 1.0f  // Bottom left
};

static const GLuint indices[] =
{
    0, 1, 2,
    2, 3, 0
};

int main()
{
    rain::Application my_game(1920, 1080, "My Game Name");

    // Shader
    Shader base_program("shaders/base.vert", "shaders/base.frag");

    base_program.use();

    // Create a buffer to pass our vertices to OpenGL
    GLuint vao, vbo, ebo;

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo); // Give 'vbo' a unique ID
    glBindBuffer(GL_ARRAY_BUFFER, vbo); // Tell OpenGL any GL_ARRAY_BUFFER commands pertain to 'vbo'
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); // Give our vertices to OpenGL

    // An Element Array Buffer allows OpenGL to re-use vertices when drawing a primitive
    glGenBuffers(1, &ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Load an image and create a texture
    int w, h, channels;
    unsigned char* image_data = stbi_load("assets/basic_hatchet.png", &w, &h, &channels, 0);

    GLint format = GL_RED;

    switch(channels)
    {
        case 2:
            format = GL_RG;
            break;

        case 3:
            format = GL_RGB;
            break;

        case 4:
            format = GL_RGBA;
            break;
    }

    GLuint texture;
    glGenTextures(1, &texture); // Give 'texture' a unique ID that OpenGL can use to reference it
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, format, w, h, 0, format, GL_UNSIGNED_BYTE, image_data);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(image_data);

    // Matrix tests
    linear::mat4 model = linear::identity();
    linear::mat4 projection = linear::identity();

    linear::scale(model, linear::vec3(256.0, 256.0, 1.0));
    linear::translate(model, linear::vec3(1.0, 1.0, 0.0));

    linear::ortho(projection, -960.0, 960.0, 540.0, -540.0, 0.0, 1000.0);

    // Give the matrix to the shader
    base_program.setMat4("model", model);
    base_program.setMat4("projection", projection);

    // Tell OpenGL how to interpret our vertex data
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));

    // Main window loop
    while(my_game.is_running())
    {
        glClearColor(0.1f, 0.05f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        base_program.setFloat("time", glfwGetTime());

        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        my_game.present();
    }

    glDisableVertexAttribArray(0);
    glDisableVertexAttribArray(1);

    return 0;
}
