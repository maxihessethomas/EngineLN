#define STB_IMAGE_IMPLEMENTATION

#include "EngineLN.h"

bool EngineLN::App::init()
{
    if (!glfwInit())
    {
        printf("INFO: glfwInit() failed");
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_DECORATED, GL_FALSE);

    window = glfwCreateWindow(width, height, name.c_str(), nullptr, nullptr);

    if (!window) {
        printf("INFO: glfwCreateWindow() failed");
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        printf("INFO: gladLoadGLLoader() failed");
        glfwTerminate();
        return false;
    }

    if (enet_initialize() != 0)
    {
        printf("INFO: ENet initialisation failed");
        return false;
    }

    glfwSwapInterval(0);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_FRAMEBUFFER_SRGB);

    sceneVertexShader = readShader("shaders/lighting.vert");
    sceneFragmentShader = readShader("shaders/lighting.frag");
    sceneShader.init(sceneVertexShader.c_str(), sceneFragmentShader.c_str());

    skyboxVertexShader = readShader("shaders/textured_skybox.vert");
    skyboxFragmentShader = readShader("shaders/textured_skybox.frag");
    skyboxShader.init(skyboxVertexShader.c_str(), skyboxFragmentShader.c_str());

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    if (glfwRawMouseMotionSupported())
        glfwSetInputMode(window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);

    glfwSetWindowUserPointer(window, this);
    glfwSetCursorPosCallback(window, mouseCallback);

    Mesh SponzaAtrium;
    SponzaAtrium.init("assets/sponza_atlas.obj", "textures/sponza_atlas_diffuse.png", "textures/sponza_lightmap.png");
    Mesh shotgun;
    shotgun.init("assets/c_shotgun.obj", "textures/c_shotgun.png", "textures/sponza_lightmap.png");
    Mesh cube;
    cube.init("assets/cube.obj", "textures/grid.png");

    meshes.push_back(SponzaAtrium);
    meshes.push_back(shotgun);
    meshes.push_back(cube);

    AABB bounding_box;

    findAABBVertices(bounding_box, shotgun.vertices);


/*   collisionScene.addMesh(SponzaAtrium); */

    skybox.init();

    return true;
}

void EngineLN::App::run()
{
    MeshesBeginDrawing(sceneShader, player, meshes);
    SkyboxBeginDrawing(skyboxShader, player, skybox);

    double initTime = glfwGetTime();
    float deltaTime = 0.0f;

    while (!glfwWindowShouldClose(window))
    {
        double currentTime = glfwGetTime();
        deltaTime = static_cast<float>(currentTime - initTime);
        initTime = currentTime;

        glClearColor(0.0, 0.0, 0.0, 0.0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        MeshesDraw(sceneShader, player, meshes);
        SkyboxDraw(skyboxShader, player, skybox);

        keyInput(window, player, deltaTime);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

void EngineLN::App::shutdown()
{

    enet_deinitialize();

    glfwDestroyWindow(window);
    glfwTerminate();
}

void EngineLN::Mesh::init(const char* objFilePath)
{
    readOBJ(objFilePath, vertices, indices);
}

/* void EngineLN::Mesh::init(const char* objFilePath,
    const char* textureFilePath,
    bool isTextured)
{
    readOBJ(objFilePath, vertices, indices);

    if (isTextured)
    {
        glGenTextures(1, &DiffuseID);
    }

    this->isTextured = isTextured;
    this->textureFilePath = textureFilePath;
} */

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

void EngineLN::Skybox::init()
{
    vertices = {
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,
        1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        1.0f, -1.0f, -1.0f,
        1.0f, -1.0f,  1.0f,
        1.0f,  1.0f,  1.0f,
        1.0f,  1.0f,  1.0f,
        1.0f,  1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        1.0f,  1.0f,  1.0f,
        1.0f,  1.0f,  1.0f,
        1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        -1.0f,  1.0f, -1.0f,
        1.0f,  1.0f, -1.0f,
        1.0f,  1.0f,  1.0f,
        1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
        1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
        1.0f, -1.0f,  1.0f
    };

    glGenTextures(1, &TextureID);
}

void EngineLN::Skybox::sendToGPU()
{
    // VAO creation and binding
    glGenVertexArrays(1, &VertexArrayID);
    glBindVertexArray(VertexArrayID);

    // VBO creation and binding
    glGenBuffers(1, &VertexBufferID);
    glBindBuffer(GL_ARRAY_BUFFER, VertexBufferID);

    // Sending vertex data to GPU via VBO
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    // Sending attribute pointer to GPU via VAO.
    // This attribute accounts for the first three values which are the x, y and z values of a vertex
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), 0);
    // layout = 0
    glEnableVertexAttribArray(0);

    // OpenGL Texture binding
    glBindTexture(GL_TEXTURE_2D, TextureID);

    // Sending texture data to GPU via OpenGL Texture
    glTexParameterf(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameterf(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameterf(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    for (int i = 0; i < 6; i++) {
        unsigned char* data = stbi_load(SkyboxFaces[i], &CubeMapWidth, &CubeMapHeight, &CubeMapChannelCount, 0);
        if (data) {
            GLenum format = (CubeMapChannelCount == 4) ? GL_RGBA : GL_RGB;
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, format, CubeMapWidth, CubeMapHeight, 0, format, GL_UNSIGNED_BYTE, data);
            stbi_image_free(data);
        } else {
            std::cout << SkyboxFaces[i];
        }
    }

    // unbinding OpenGL Texture
    glBindTexture(GL_TEXTURE_CUBE_MAP, 0);

    // unbinding VBO
    glBindVertexArray(0);
    // unbinding VAO
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

glm::vec3 EngineLN::Camera::getForward() const
{
    return {
        cosf(pitch) * sinf(yaw),
        sinf(pitch),
        -cosf(pitch) * cosf(yaw)
    };
}

glm::vec3 EngineLN::Camera::getRight() const
{
    return {
        cosf(yaw),
        0.0f,
        sinf(yaw)
    };
}

glm::vec3 EngineLN::Camera::getUp() const
{
    return glm::normalize(glm::cross(getRight(), getForward()));
}

glm::mat4 EngineLN::Camera::view() const
{
    return glm::lookAt(
        position,
        position + getForward(),
        getUp()
    );
}

glm::mat4 EngineLN::Camera::perspective() const
{
    return glm::perspective(
        glm::radians(fov),
        aspect,
        near,
        far
    );
}

void EngineLN::Shader::createShader(unsigned int& shader, const char* shaderSource, GLenum type)
{
    shader = glCreateShader(type);
    glShaderSource(shader, 1, &shaderSource, NULL);
    glCompileShader(shader);

    int success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cout << "SHADER COMPILE ERROR:\n" << infoLog << '\n';
    }
}

void EngineLN::Shader::createProgram(unsigned int& program, std::vector<unsigned int> shader)
{
    program = glCreateProgram();
    for (int i = 0; i < shader.size(); i++)
    {
        glAttachShader(program, shader[i]);
    }
    glLinkProgram(program);

    glLinkProgram(program);
    int success;
    char infoLog[512];
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
}

void EngineLN::Shader::init(const char* vertexShaderSource, const char* fragmentShaderSource)
{
    createShader(vertexShader, vertexShaderSource, GL_VERTEX_SHADER);
    createShader(fragmentShader, fragmentShaderSource, GL_FRAGMENT_SHADER);
    std::vector<unsigned int> shaders{vertexShader, fragmentShader};
    createProgram(shaderProgram, shaders);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

void EngineLN::Shader::use() const
{
    glUseProgram(shaderProgram);
}

void EngineLN::Shader::mat4Set(const char* name, const glm::mat4 matrix) const
{
    unsigned int location = glGetUniformLocation(shaderProgram, name);
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}

void EngineLN::Shader::vec4Set(const char* name, const glm::vec4 vector) const
{
    unsigned int location = glGetUniformLocation(shaderProgram, name);
    glUniform4f(location, vector.x, vector.y, vector.z, vector.w);
}

void EngineLN::Shader::vec3Set(const char* name, const glm::vec3 vector) const
{
    unsigned int location = glGetUniformLocation(shaderProgram, name);
    glUniform3f(location, vector.x, vector.y, vector.z);
}

void EngineLN::Shader::floatSet(const char* name, const float x) const
{
    unsigned int location = glGetUniformLocation(shaderProgram, name);
    glUniform1f(location, x);
}

void EngineLN::Shader::intSet(const char* name, const int x) const
{
    unsigned int location = glGetUniformLocation(shaderProgram, name);
    glUniform1i(location, x);
}

EngineLN::Shader::~Shader() {
    glDeleteProgram(shaderProgram);
}

void EngineLN::Player::update(const glm::vec3& wishDirection, float deltaTime)
{
    glm::vec3 direction = {
        wishDirection.x,
        0.0f,
        wishDirection.z
    };

    float length = glm::length(direction);
    if (length > 0.001f)
        direction /= length;

    if (isGrounded)
    {
        applyFriction(deltaTime);
        accelerate(direction,
            groundedMaximumSpeed,
            groundedAcceleration,
            deltaTime
        );

        if (jump)
        {
            velocity.y = jumpSpeed;
            isGrounded = false;
        }
    } else {
        accelerate(direction,
            groundedMaximumSpeed,
            groundedAcceleration,
            deltaTime
        );

        velocity.y -= gravity * deltaTime;
    }

    position += velocity * deltaTime;
    camera.position = position;

    jump = false;

}

void EngineLN::Player::accelerate(const glm::vec3& wishDirection,
    float wishSpeed,
    float acceleration,
    float deltaTime
)
{
    float currentSpeed = glm::dot(velocity, wishDirection);
    float addSpeed = wishSpeed - currentSpeed;

    if (addSpeed <= 0.0f || wishSpeed <= 0.0f)
        return;

    float accelerationSpeed = std::min((acceleration * deltaTime * wishSpeed), addSpeed);
    velocity += wishDirection * accelerationSpeed;
}

void EngineLN::Player::applyFriction(float deltaTime)
{
    glm::vec3 horizontalVelocity(velocity.x,
        0.0f,
        velocity.z
    );

    float speed = glm::length(horizontalVelocity);

    if (speed < 0.001f)
        return;

    float control = std::max(speed, stopSpeed);
    float drop = control * groundedFriction * deltaTime;
    float newSpeed = std::max(0.0f, speed - drop);

    horizontalVelocity *= newSpeed / speed;

    velocity.x = horizontalVelocity.x;
    velocity.z = horizontalVelocity.z;
}

void readOBJ(const char* path,
    std::vector<EngineLN::Vertex>& vertices,
    std::vector<unsigned int>& indices
)
{
    std::ifstream file(path);
    std::string line;

    vertices.clear();
    indices.clear();

    std::vector<glm::vec3> positions;
    std::vector<glm::vec2> texcoords;
    std::vector<glm::vec3> normals;

    while(std::getline(file, line)) {
        std::stringstream stream(line);
        std::string type;
        stream >> type;

        EngineLN::Vertex vertex;
        glm::vec3 position, normal;
        glm::vec2 texcoord;

        if (type == "v") {
            stream >> position.x >> position.y >> position.z;
            positions.push_back(position);
        } else if (type == "vt") {
            stream >> texcoord.x >> texcoord.y;
            texcoord.y = 1.0f - texcoord.y;
            texcoords.push_back(texcoord);
        } else if (type == "vn") {
            stream >> normal.x >> normal.y >> normal.z;
            normals.push_back(normal);
        } else if (type == "f") {
            std::string token;

            while (stream >> token) {
                std::replace(token.begin(), token.end(), '/', ' ');
                std::stringstream stream(token);

                int vertexIndex, textureIndex, normalIndex;

                stream >> vertexIndex >> textureIndex >> normalIndex;

                vertex.position = positions[vertexIndex - 1];
                vertex.texcoord = texcoords[textureIndex - 1];
                vertex.normal = normals[normalIndex - 1];

                vertices.push_back(vertex);
                indices.push_back(static_cast<int>(vertices.size() - 1));
            }
        }
    }
}

std::string readShader(const char* path)
{
    std::ifstream file(path);
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

// Draw functions for objects (no texture)
void MeshesBeginDrawing(const EngineLN::Shader& shader,
    const EngineLN::Player& player,
    std::vector<EngineLN::Mesh>& meshes
)
{
    shader.use();

    // camera stuff
    shader.mat4Set("perspective", player.camera.perspective());
    shader.mat4Set("model", glm::scale(glm::mat4(1.0f), glm::vec3(0.1f, 0.1f, 0.1f)));
    shader.intSet("material.diffuse", 0);
    shader.intSet("material.specular", 1);
    shader.intSet("material.normal", 2);
    shader.floatSet("material.shininess", 32.0f);

    for (auto& mesh : meshes) {
        // sending a mesh's vertex data and texture data (if textured) to the GPU
        mesh.sendToGPU();
    }
}

void MeshesDraw(const EngineLN::Shader& shader,
    const EngineLN::Player& player,
    std::vector<EngineLN::Mesh>& meshes
)
{
    shader.use();

    // sending the view matrix and camera position to the GPU //
    shader.mat4Set("view", player.camera.view());
    shader.vec3Set("viewPos", player.camera.position);

    for (auto& mesh : meshes) {
        // drawing each mesh
        mesh.draw();
    }
}

// Draw functions for skybox
void SkyboxBeginDrawing(const EngineLN::Shader& shader,
    const EngineLN::Player& player,
    EngineLN::Skybox& skybox
)
{
    shader.use();
    // camera stuff
    shader.mat4Set("perspective", player.camera.perspective());

    skybox.sendToGPU();

}

void SkyboxDraw(const EngineLN::Shader& shader,
    const EngineLN::Player& player,
    EngineLN::Skybox& skybox
)
{
    shader.use();

    glDepthFunc(GL_LEQUAL);

    // sending the view matrix to the GPU //
    shader.mat4Set("view", player.camera.view());

    glBindVertexArray(skybox.VertexArrayID);

    glActiveTexture(GL_TEXTURE0);

    glDrawArrays(GL_TRIANGLES, 0, 36);

    glBindVertexArray(0);

    glDepthFunc(GL_LESS);
}

void keyInput(GLFWwindow* window, EngineLN::Player &player, float deltaTime)
{
    glm::vec3 unscaledForward = player.camera.getForward();
    glm::vec3 unscaledRight = player.camera.getRight();
    glm::vec3 unscaledUp = player.camera.getUp();

    glm::vec3 forward = unscaledForward * 10.0f;
    glm::vec3 right = unscaledRight * 10.0f;
    glm::vec3 up = unscaledUp * 10.0f;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        player.camera.position.x += deltaTime * forward.x;
        player.camera.position.z += deltaTime * forward.z;
    }

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        player.camera.position.x -= deltaTime * forward.x;
        player.camera.position.z -= deltaTime * forward.z;
    }

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        player.camera.position.x += deltaTime * right.x;
        player.camera.position.z += deltaTime * right.z;
    }

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        player.camera.position.x -= deltaTime * right.x;
        player.camera.position.z -= deltaTime * right.z;
    }

    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        player.camera.position.y += deltaTime * up.y;
    }

    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        player.camera.position.y -= deltaTime * up.y;
    }
}

void mouseInput(EngineLN::Camera &camera, double xpos, double ypos, float sensitivity)
{
    static bool firstMouse = false;
    static float lastX;
    static float lastY;

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
        return;
    }

    float dx = xpos - lastX;
    float dy = ypos - lastY;

    lastX = xpos;
    lastY = ypos;

    camera.yaw += dx * sensitivity;
    camera.pitch -= dy * sensitivity;

    if (camera.pitch > degreesToRadians(89)) camera.pitch = degreesToRadians(89);
    if (camera.pitch < degreesToRadians(-89)) camera.pitch = degreesToRadians(-89);
}

void mouseCallback(GLFWwindow* window, double xpos, double ypos)
{
    auto* app = static_cast<EngineLN::App*>(glfwGetWindowUserPointer(window));
    if (app)
        mouseInput(app->player.camera, xpos, ypos, 0.002f);
}

float degreesToRadians(float angle) { return angle * (M_PI / 180); }

/* void findAABBVertices(EngineLN::AABB &bounding_box, std::vector<EngineLN::Vertex> vertices)
{
    /*
     * 0 = [x, y, z],
     * 1 = [x, -y, z],
     * 2 = [x, -y, -z],
     * 3 = [x, y, -z],
     * 4 = [-x, y, z],
     * 5 = [-x, -y, z],
     * 6 = [-x, -y, -z],
     * 7 = [-x, y, -z]

    if (!vertices.empty())
    {
        for (auto& vertex : vertices)
        {
            // checking for index 0
            if (vertex.position.x >= bounding_box.vertices[0].position.x ||
                vertex.position.y >= bounding_box.vertices[0].position.y ||
                vertex.position.z >= bounding_box.vertices[0].position.z)
                bounding_box.vertices[0] = vertex;

            // checking for index 1
            if (vertex.position.x >= bounding_box.vertices[1].position.x ||
                vertex.position.y <= bounding_box.vertices[1].position.y ||
                vertex.position.z >= bounding_box.vertices[1].position.z)
                bounding_box.vertices[1] = vertex;

            // checking for index 2
            if (vertex.position.x >= bounding_box.vertices[2].position.x ||
                vertex.position.y <= bounding_box.vertices[2].position.y ||
                vertex.position.z <= bounding_box.vertices[2].position.z)
                bounding_box.vertices[2] = vertex;

            // checking for index 3
            if (vertex.position.x >= bounding_box.vertices[3].position.x ||
                vertex.position.y >= bounding_box.vertices[3].position.y ||
                vertex.position.z <= bounding_box.vertices[3].position.z)
                bounding_box.vertices[3] = vertex;

            // checking for index 4
            if (vertex.position.x <= bounding_box.vertices[4].position.x ||
                vertex.position.y >= bounding_box.vertices[4].position.y ||
                vertex.position.z >= bounding_box.vertices[4].position.z)
                bounding_box.vertices[4] = vertex;

            // checking for index 5
            if (vertex.position.x <= bounding_box.vertices[5].position.x ||
                vertex.position.y <= bounding_box.vertices[5].position.y ||
                vertex.position.z >= bounding_box.vertices[5].position.z)
                bounding_box.vertices[5] = vertex;

            // checking for index 6
            if (vertex.position.x <= bounding_box.vertices[6].position.x ||
                vertex.position.y <= bounding_box.vertices[6].position.y ||
                vertex.position.z <= bounding_box.vertices[6].position.z)
                bounding_box.vertices[6] = vertex;

            // checking for index 7
            if (vertex.position.x <= bounding_box.vertices[7].position.x ||
                vertex.position.y >= bounding_box.vertices[7].position.y ||
                vertex.position.z <= bounding_box.vertices[7].position.z)
                bounding_box.vertices[7] = vertex;
        }
    }

}
*/

void sentToGPU()
{

}
