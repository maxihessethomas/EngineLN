#include <GLFW/glfw3.h>

#include "GLFW.hpp"
#include "../common/enums.h"

void EngineLN::WINDOW::GLFW::_init(glfw_settings* settings)
{
    if (!glfwInit())
    {
        printf("glfwInit: FAILED\n");
        return;
    } else
    {
        printf("glfwInit: SUCCESS\n");
    }

    if (settings->glfw_api == API::OPENGL)
    {
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, settings->glfw_version_major);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, settings->glfw_version_minor);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
        glfwWindowHint(GLFW_DECORATED, GL_FALSE);
    } else if (settings->glfw_api == API::VULKAN)
    {
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
    } else if (settings->glfw_api == API::METAL)
    {
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    }

    glfwGetVersion(&settings->glfw_version_major, &settings->glfw_version_minor, nullptr);

/*     glfw_monitor = glfwGetPrimaryMonitor();

    if (!glfw_monitor)
    {
        glfwTerminate();
        printf("glfwGetPrimaryMonitor: FAILED\n");
    } else
    {
        printf("glfwGetPrimaryMonitor: SUCCESS\n");
    } */

    glfw_window = glfwCreateWindow(settings->glfw_windowed_width, settings->glfw_windowed_height, "EngineLN", nullptr, nullptr);

    if (!glfw_window)
    {
        glfwTerminate();
        printf("glfwCreateWindow: FAILED\n");
        return;
    } else
    {
        printf("glfwCreateWindow: SUCCESS\n");
    }

    glfwMakeContextCurrent(glfw_window);
    glfwSwapInterval(0);
}

void EngineLN::WINDOW::GLFW::_main_loop()
{
    while (!glfwWindowShouldClose(glfw_window))
    {
        glfwSwapBuffers(glfw_window);
        glfwPollEvents();
    }
}



/* void EngineLN::HARDWARE::GLFW::toggle_fullscreen()
{
    glfwSetWindowMonitor(
        glfw_window,
        glfw_monitor,
        glfw_xpos,
        glfw_ypos,
        glfw_windowed_width,
        glfw_windowed_height,
        glfw_refresh_rate
    );
} */
