#pragma once

#include <GLFW/glfw3.h>
#include <string>

#include "../common/enums.h"

namespace EngineLN::WINDOW::GLFW
{
    inline GLFWwindow*              glfw_window;
    inline GLFWmonitor*             glfw_monitor;
    inline GLFWvidmode*             glfw_vidmode;

    inline bool                     glfw_running;

    struct glfw_settings
    {
        API                         glfw_api;
        WINDOWMODE                  glfw_window_mode;

        std::string                 glfw_name;

        int                         glfw_xpos, glfw_ypos,
                                    glfw_windowed_width, glfw_windowed_height,
                                    glfw_version_major, glfw_version_minor;

        float                       glfw_refresh_rate;
    };

    void                            _init(glfw_settings* settings);
    void                            _main_loop();
    void                            _toggle_fullscreen();
}
