#include "shader.hpp"
#include "linear.hpp"
#include "rain.hpp"

static const std::vector<rain::Vertex> vertices =
{
    // Position         // UV       // Normal Vector
    { {-0.5f,  0.5f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f, 1.0f} }, // Top left
    { { 0.5f,  0.5f, 0.0f}, {1.0f, 0.0f}, {0.0f, 0.0f, 1.0f} }, // Top right
    { { 0.5f, -0.5f, 0.0f}, {1.0f, 1.0f}, {0.0f, 0.0f, 1.0f} }, // Bottom right
    { {-0.5f, -0.5f, 0.0f}, {0.0f, 1.0f}, {0.0f, 0.0f, 1.0f} }  // Bottom left
};

static const std::vector<GLuint> indices =
{
    0, 1, 2,
    2, 3, 0
};

int main()
{
    rain::Application my_game(1920, 1080, "My Game Name");

    // Basic shader which has a single texture uniform
    Shader base_program("shaders/base.vert", "shaders/base.frag");
    base_program.use();

    // Create a mesh
    rain::Mesh quad(vertices, indices);

    // Generate a texture and place it in slot 0 of the GPU
    rain::Texture2D axe_texture("assets/basic_hatchet.png");
    axe_texture.bind(0);

    // Matrix tests
    linear::mat4 model = linear::identity();
    linear::mat4 projection = linear::identity();

    linear::scale(model, linear::vec3(256.0, 256.0, 1.0));
    linear::translate(model, linear::vec3(1.0, 1.0, 0.0));

    linear::ortho(projection, -960.0, 960.0, 540.0, -540.0, -1.0, 1000.0);

    // Give the matrix to the shader
    base_program.setMat4("model", model);
    base_program.setMat4("projection", projection);
    base_program.setInt("albedo", 0); // The albedo texture will always be read from slot 0

    // Main window loop
    while(my_game.is_running())
    {
        glClearColor(0.1f, 0.05f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw our quad after clearing the screen
        quad.draw();

        my_game.present();
    }

    return 0;
}
