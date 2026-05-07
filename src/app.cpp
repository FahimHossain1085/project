#include "app.hpp"
#include <iostream>

bool App::init()
{
    if (!glfwInit())
    {
        std::cout << "Failed to initialize GLFW" << std::endl;
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    m_window = glfwCreateWindow(kWindowWidth, kWindowHeight, "Interactive 2D Visualizer", nullptr, nullptr);
    if (!m_window)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(m_window);
    glfwSetFramebufferSizeCallback(m_window, framebufferSizeCallback);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return false;
    }

    std::string shaderError;
    if (!m_renderer.init(&shaderError))
    {
        std::cout << "Failed to initialize renderer: " << shaderError << std::endl;
        return false;
    }

    return true;
}

void App::run()
{
    Vec4 clearColor{0.08f, 0.09f, 0.12f, 1.0f};
    Vec4 gridColor{0.2f, 0.2f, 0.25f, 1.0f};
    Vec4 xAxisColor{0.9f, 0.2f, 0.2f, 1.0f};
    Vec4 yAxisColor{0.2f, 0.9f, 0.3f, 1.0f};
    Vec4 algoColor{1.0f, 0.85f, 0.2f, 1.0f};

    Mat3 view = Mat3::identity();

    while (!glfwWindowShouldClose(m_window))
    {
        m_input.update(m_window, m_scene);

        m_renderer.beginFrame(clearColor);

        if (m_scene.showGrid())
        {
            m_renderer.drawLines(m_scene.buildGridLines(), view, gridColor, 1.0f);
        }
        if (m_scene.showAxes())
        {
            m_renderer.drawLines(m_scene.buildXAxisLines(), view, xAxisColor, 2.0f);
            m_renderer.drawLines(m_scene.buildYAxisLines(), view, yAxisColor, 2.0f);
        }

        Mat3 model = m_scene.modelMatrix();
        Mat3 mvp = Mat3::multiply(view, model);
        m_renderer.drawPoints(m_scene.buildAlgorithmPoints(), mvp, algoColor, 6.0f);

        glfwSwapBuffers(m_window);
        glfwPollEvents();
    }
}

void App::shutdown()
{
    m_renderer.shutdown();

    if (m_window)
    {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }

    glfwTerminate();
}

void App::framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}
