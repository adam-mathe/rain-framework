#include <iostream>
#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace rain
{
    struct Vertex
    {
        linear::vec3 position;
        linear::vec2 uv;
        linear::vec3 normal;
    };

    class Mesh
    {
        public:
            Mesh(const std::vector<rain::Vertex>& vertices, const std::vector<GLuint>& indices)
            {
                glGenVertexArrays(1, &vao);
                glBindVertexArray(vao);

                glGenBuffers(1, &vbo);
                glBindBuffer(GL_ARRAY_BUFFER, vbo);
                glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

                glGenBuffers(1, &ebo);
                glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
                glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);

                // Tell OpenGL how to interpret our vertex data
                glEnableVertexAttribArray(0);
                glEnableVertexAttribArray(1);
                glEnableVertexAttribArray(2);
                glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
                glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
                glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float)));

                glBindVertexArray(0);
            };
            void draw()
            {
                glBindVertexArray(vao);
                lDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
            }
        private:
            GLuint vao, vbo, ebo;
    };

    class Texture2D
    {
        public:
            Texture2D(const std::string& path)
            {
                // Load an image and create a texture
                int w, h, channels;
                unsigned char* image_data = stbi_load(path.c_str(), &w, &h, &channels, 0);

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

                glGenTextures(1, &id); // Give 'texture' a unique ID that OpenGL can use to reference it
                glBindTexture(GL_TEXTURE_2D, id); // Tell OpenGL the texture id we are currently editing
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
                glTexImage2D(GL_TEXTURE_2D, 0, format, w, h, 0, format, GL_UNSIGNED_BYTE, image_data);
                glGenerateMipmap(GL_TEXTURE_2D);

                stbi_image_free(image_data);
            };
            void bind(const int& index)
            {
                // In the future convert index to a GLUint i.e. GL_TEXTURE3 //
                glActiveTexture(GL_TEXTURE0); // Tell OpenGL we are targetting texture slot 0
                glBindTexture(GL_TEXTURE_2D, id);
            }
        private:
            GLuint id;
    };

    enum RESOURCE_TYPE
    {
        TEXTURE
    };

    class ResourceManager
    {
        public:
            void generate_resource(const std::string& path, rain::RESOURCE_TYPE type, const std::string& id)
            {
                // if type == rain::RESOURCE_TYPE::TEXTURE
                //
                // Maybe we can hash their string id and use a hash map
            }
        private:
            unsigned int resources[];
    };

    class Application
    {
        public:
            double delta_time;

            Application(int w, int h, std::string title)
            {
                // Create our window
                glfwInit();
                glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4); // OpenGL 4.1 is the latest version supported on MacOS
                glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
                glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
                window = glfwCreateWindow(w, h, title.c_str(), NULL, NULL);
                glfwMakeContextCurrent(window);

                // And initalize GLAD so we can access OpenGL functions
                if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
                {
                    std::cout << "Failed to initalize GLAD";
                }
            }

            bool is_running() const
            {
                return !glfwWindowShouldClose(window);
            }

            void present()
            {
                double current_frame = glfwGetTime();

                delta_time = current_frame - previous_frame;
                previous_frame = glfwGetTime();

                glfwSwapBuffers(window);
                glfwPollEvents();
            }

        private:
            GLFWwindow* window;
            ResourceManager* resources;
            double previous_frame;
    };
}
