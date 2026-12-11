
#pragma once

#include <GL/glew.h>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

class Image {

private:

    GLuint texture = 0;
    GLuint shader = 0;
    GLuint VAO = 0;
    GLuint VBO = 0;

    int imgW = 0;
    int imgH = 0;

    int screenW = 800;
    int screenH = 600;

    GLuint createShader(GLenum type, const char* source) {

        GLuint s = glCreateShader(type);

        glShaderSource(s, 1, &source, NULL);
        glCompileShader(s);

        GLint success;
        glGetShaderiv(s, GL_COMPILE_STATUS, &success);

        if (!success) {
            char log[512];
            glGetShaderInfoLog(s, 512, NULL, log);
            std::cout << "Shader Error: " << log << std::endl;
        }

        return s;
    }

public:

    void setScreenSize(int w, int h) {
        screenW = w;
        screenH = h;
    }

    bool init(int width, int height) {

        screenW = width;
        screenH = height;

        const char* vertex = R"(
            #version 330 core

            layout(location = 0) in vec2 pos;
            layout(location = 1) in vec2 uv;

            out vec2 TexCoord;

            uniform vec2 resolution;
            uniform vec2 position;
            uniform vec2 size;

            void main() {

                vec2 pixel = pos * size + position;

                vec2 clip = vec2(
                    pixel.x / resolution.x * 2.0 - 1.0,
                    1.0 - pixel.y / resolution.y * 2.0
                );

                gl_Position = vec4(clip, 0.0, 1.0);

                TexCoord = uv;
            }
        )";

        const char* fragment = R"(
            #version 330 core

            in vec2 TexCoord;
            out vec4 FragColor;

            uniform sampler2D imageTexture;

            void main() {
                FragColor = texture(imageTexture, TexCoord);
            }
        )";

        GLuint vs = createShader(GL_VERTEX_SHADER, vertex);
        GLuint fs = createShader(GL_FRAGMENT_SHADER, fragment);

        shader = glCreateProgram();

        glAttachShader(shader, vs);
        glAttachShader(shader, fs);
        glLinkProgram(shader);

        GLint success;
        glGetProgramiv(shader, GL_LINK_STATUS, &success);

        glDeleteShader(vs);
        glDeleteShader(fs);

        if (!success) {
            std::cout << "Shader Linking Failed!\n";
            return false;
        }

        float vertices[] = {

            // Position     // UV
            0, 0,            0, 0,
            0, 1,            0, 1,
            1, 0,            1, 0,
            1, 1,            1, 1
        };

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);

        glBufferData(
            GL_ARRAY_BUFFER,
            sizeof(vertices),
            vertices,
            GL_STATIC_DRAW
        );

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE,
                              4 * sizeof(float), (void*)0);

        glEnableVertexAttribArray(0);

        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE,
                              4 * sizeof(float), (void*)(2 * sizeof(float)));

        glEnableVertexAttribArray(1);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        return true;
    }

    bool load(const char* path) {

        int channels;

        unsigned char* pixels = stbi_load(
            path, &imgW, &imgH, &channels, STBI_rgb_alpha
        );

        if (!pixels) {
            std::cout << "Image Load Failed: " << path << std::endl;
            return false;
        }

        if (texture) {
            glDeleteTextures(1, &texture);
        }

        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RGBA,
            imgW,
            imgH,
            0,
            GL_RGBA,
            GL_UNSIGNED_BYTE,
            pixels
        );

        stbi_image_free(pixels);

        return true;
    }

    void draw(float x, float y, float width, float height) {

        if (!texture) return;

        glUseProgram(shader);

        glUniform2f(
            glGetUniformLocation(shader, "resolution"),
            (float)screenW, (float)screenH
        );

        glUniform2f(
            glGetUniformLocation(shader, "position"),
            x, y
        );

        glUniform2f(
            glGetUniformLocation(shader, "size"),
            width, height
        );

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture);

        glUniform1i(
            glGetUniformLocation(shader, "imageTexture"),
            0
        );

        glBindVertexArray(VAO);

        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    }

    // Original image size
    void draw(float x, float y) {
        draw(x, y, (float)imgW, (float)imgH);
    }

    void shutdown() {

        if (texture) glDeleteTextures(1, &texture);
        if (VBO) glDeleteBuffers(1, &VBO);
        if (VAO) glDeleteVertexArrays(1, &VAO);
        if (shader) glDeleteProgram(shader);

        texture = 0;
        VBO = 0;
        VAO = 0;
        shader = 0;
    }
};
