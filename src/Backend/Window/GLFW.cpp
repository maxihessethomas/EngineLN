#include <GLFW/glfw3.h>
#include <iostream>

#include "../../../include/common/enums.h"

namespace EngineLN::Backend::GLFW
{
    API api = API::UNDEFINED;
    GLFWwindow* window = NULL;
    GLFWmonitor* monitor = NULL;
    GLFWvidmode* video_mode = NULL;

    WINDOWMODE window_mode = WINDOWMODE::WINDOWED;

    int windowed_width{}, windowed_height{}, fullscreen_width{}, fullscreen_height{};

    bool init(API api, WINDOWMODE window_mode)
    {
        glfwInit();
        glfwSetErrorCallback([](int error, const char* description)
            { std::cout << "GLFW Error (" << std::to_string(error) << "): " << description << "\n"; }
        );

        if (api == API::OPENGL)
        {
            glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
            glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
            glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
            glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
            glfwWindowHint(GLFW_DECORATED, GL_FALSE);
        } else if (api == API::VULKAN)
        {
            glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
            glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
        }

    }

    bool createWindow(int width, int windowed_height, std::string name)
    {
        windowed_width = windowed_width;
        window = glfwCreateWindow(width, height, name.c_str(), nullptr, nullptr);

        if (!window) {
            printf("INFO: glfwCreateWindow() failed");
            glfwTerminate();
            return false;
        }

        glfwMakeContextCurrent(window);
    }

}
