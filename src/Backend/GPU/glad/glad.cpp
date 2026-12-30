#include <glad/glad.h>

namespace EngineLN::Backend::GLAD
{
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        printf("INFO: gladLoadGLLoader() failed");
        glfwTerminate();
        return false;
    }
}
