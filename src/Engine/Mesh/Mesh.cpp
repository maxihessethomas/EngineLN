#include "Mesh.h"

void EngineLN::Mesh::init(const char* objFilePath,
    const char* diffuseFilePath
)
{
    readOBJ(objFilePath, vertices, indices);

    glGenTextures(1, &DiffuseID);

    this->diffuseFilePath = diffuseFilePath;
}

void EngineLN::Mesh::init(const char* objFilePath,
    const char* diffuseFilePath,
    const char* specularFilePath
)
{
    readOBJ(objFilePath, vertices, indices);

    glGenTextures(1, &DiffuseID);
    glGenTextures(1, &SpecularID);

    this->diffuseFilePath = diffuseFilePath;
    this->specularFilePath = specularFilePath;
}

void EngineLN::Mesh::init(const char* objFilePath,
    const char* diffuseFilePath,
    const char* specularFilePath,
    const char* normalFilePath
)
{
    readOBJ(objFilePath, vertices, indices);

    glGenTextures(1, &DiffuseID);
    glGenTextures(1, &SpecularID);
    glGenTextures(1, &NormalID);

    this->diffuseFilePath = diffuseFilePath;
    this->specularFilePath = specularFilePath;
    this->normalFilePath = normalFilePath;
}

void EngineLN::Mesh::sendToGPU()
{
    // VAO creation and binding
    glGenVertexArrays(1, &VertexArrayID);
    glBindVertexArray(VertexArrayID);

    // VBO creation and binding
    glGenBuffers(1, &VertexBufferID);
    glBindBuffer(GL_ARRAY_BUFFER, VertexBufferID);

    // EBO creation and binding
    glGenBuffers(1, &ElementBufferID);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ElementBufferID);

    // sending vertex data to GPU via VBO
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);
    // sending attribute pointer to GPU via VAO
    // This attribute accounts for the first three values which are the x, y and z values of a vertex (3D coords)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), 0);
    // layout = 0
    glEnableVertexAttribArray(0);
    // This attribute accounts for the third and fourth values which are u and v values of a vertex (2D texture coords)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)sizeof(glm::vec3));
    // layout = 1
    glEnableVertexAttribArray(1);
    // This attribute accounts for the fifth, sixth and seventh values which are crossed x, y and z values of a vertex (3D normal vectors)
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(sizeof(glm::vec3) + sizeof(glm::vec2)));
    // layout = 2
    glEnableVertexAttribArray(2);
    // sending index data to the GPU via EBO
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    if (DiffuseID != 0)
    {
        // OpenGL Texture creation and binding
        glBindTexture(GL_TEXTURE_2D, DiffuseID);

        // Sending texture data to GPU via OpenGL Texture
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        unsigned char* data = stbi_load(diffuseFilePath, &DiffuseWidth, &DiffuseHeight, &DiffuseChannelCount, 0);

        if (data) {
            GLenum format = (DiffuseChannelCount == 4) ? GL_RGBA : GL_RGB;
            glTexImage2D(GL_TEXTURE_2D, 0, format, DiffuseWidth, DiffuseHeight, 0, format, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);
            stbi_image_free(data);
        } else {
            std::cout << "failed";
        }

        // unbinding OpenGL Texture
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    if (SpecularID != 0)
    {
        // OpenGL Texture creation and binding
        glBindTexture(GL_TEXTURE_2D, SpecularID);

        // Sending texture data to GPU via OpenGL Texture
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        unsigned char* data = stbi_load(specularFilePath, &SpecularWidth, &SpecularHeight, &SpecularChannelCount, 0);

        if (data) {
            GLenum format = (SpecularChannelCount == 4) ? GL_RGBA : GL_RGB;
            glTexImage2D(GL_TEXTURE_2D, 0, format, SpecularWidth, SpecularHeight, 0, format, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);
            stbi_image_free(data);
        } else {
            std::cout << "failed";
        }

        // unbinding OpenGL Texture
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    if (NormalID != 0)
    {
        // OpenGL Texture creation and binding
        glBindTexture(GL_TEXTURE_2D, NormalID);

        // Sending texture data to GPU via OpenGL Texture
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        unsigned char* data = stbi_load(normalFilePath, &NormalWidth, &NormalHeight, &NormalChannelCount, 0);

        if (data) {
            GLenum format = (NormalChannelCount == 4) ? GL_RGBA : GL_RGB;
            glTexImage2D(GL_TEXTURE_2D, 0, format, NormalWidth, NormalHeight, 0, format, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);
            stbi_image_free(data);
        } else {
            std::cout << "failed";
        }

        // unbinding OpenGL Texture
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void EngineLN::Mesh::draw() {
    // bind VAO (necessary for glDrawElements)
    glBindVertexArray(VertexArrayID);

    if (DiffuseID != 0)
    {
        // bind OpenGL Texture (necessary for glDrawElements)
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, DiffuseID);
    }

    if (SpecularID != 0)
    {
        // bind OpenGL Texture (necessary for glDrawElements)
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, SpecularID);
    }

    if (NormalID != 0)
    {
        // bind OpenGL Texture (necessary for glDrawElements)
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, NormalID);
    }

    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);

    if (DiffuseID != 0 || SpecularID != 0 || NormalID != 0)
    {
        // unbind Opengl Texture
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    // unbind VAO
    glBindVertexArray(0);
}
