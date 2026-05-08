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
    glfwSetWindowUserPointer(m_window, this);
    glfwSetFramebufferSizeCallback(m_window, framebufferSizeCallback);
    glfwSetCursorPosCallback(m_window, cursorPosCallback);
    glfwSetMouseButtonCallback(m_window, mouseButtonCallback);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return false;
    }

    std::string shaderError;
    if (!m_grid.init("shaders/grid.vert", "shaders/grid.frag", &shaderError))
    {
        std::cout << "Failed to initialize grid renderer: " << shaderError << std::endl;
        return false;
    }

    if (!m_points.init("shaders/points.vert", "shaders/points.frag", &shaderError))
    {
        std::cout << "Failed to initialize point renderer: " << shaderError << std::endl;
        return false;
    }

    int fbWidth = 0;
    int fbHeight = 0;
    glfwGetFramebufferSize(m_window, &fbWidth, &fbHeight);
    handleResize(fbWidth, fbHeight);

    m_sceneManager.setGridHalfSize(50);
    m_mouse.attach(&m_scene, &m_sceneManager);
    m_mouse.setGridHalfSize(50);

    m_animation.setEnabled(true);
    m_animation.setRotationSpeed(30.0f);
    m_animation.setScaleSpeed(1.0f);
    m_animation.setScaleAmplitude(0.15f);

    return true;
}

void App::run()
{
    Vec4 clearColor{0.08f, 0.09f, 0.12f, 1.0f};
    Vec4 gridColor{0.2f, 0.2f, 0.25f, 1.0f};
    Vec4 xAxisColor{0.9f, 0.2f, 0.2f, 1.0f};
    Vec4 yAxisColor{0.2f, 0.9f, 0.3f, 1.0f};
    Vec4 algoColor{1.0f, 0.85f, 0.2f, 1.0f};
    Vec4 ddaColor{0.2f, 0.8f, 1.0f, 1.0f};
    Vec4 bresColor{1.0f, 0.4f, 0.4f, 1.0f};
    Vec4 circleColor{0.9f, 0.85f, 0.2f, 1.0f};

    Mat3 view = Mat3::identity();

    double lastTime = glfwGetTime();
    while (!glfwWindowShouldClose(m_window))
    {
        double now = glfwGetTime();
        float deltaTime = static_cast<float>(now - lastTime);
        lastTime = now;

        m_input.update(m_window, m_scene, m_sceneManager, m_mouse);
        m_animation.update(deltaTime, m_sceneManager);
        m_visualizer.update(deltaTime, m_sceneManager);

        glClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
        glClear(GL_COLOR_BUFFER_BIT);

        if (m_scene.showGrid())
        {
            m_grid.drawGrid(view, gridColor, 1.0f);
        }
        if (m_scene.showAxes())
        {
            m_grid.drawAxes(view, xAxisColor, yAxisColor, 2.0f);
            m_grid.drawOrigin(view, Vec4{1.0f, 0.7f, 0.2f, 1.0f}, 3.0f);
        }

        Mat3 model = m_scene.modelMatrix();
        Mat3 mvp = Mat3::multiply(view, model);

        if (m_scene.compareMode())
        {
            m_points.setPoints(m_scene.buildDdaPoints());
            m_points.draw(mvp, ddaColor, 6.0f);

            m_points.setPoints(m_scene.buildBresenhamPoints());
            m_points.draw(mvp, bresColor, 6.0f);

            m_points.setPoints(m_scene.buildCirclePoints());
            m_points.draw(mvp, circleColor, 6.0f);
        }
        else
        {
            m_points.setPoints(m_scene.buildAlgorithmPoints());
            m_points.draw(mvp, algoColor, 6.0f);
        }

        for (const ShapeRenderBatch& batch : m_sceneManager.buildRenderBatches())
        {
            m_points.setPoints(batch.points);
            m_points.draw(view, batch.color, batch.pointSize);
        }

        if (m_mouse.hasPreview())
        {
            m_points.setPoints(m_mouse.previewWorldPoints());
            m_points.draw(view, Vec4{0.9f, 0.9f, 0.9f, 1.0f}, 4.0f);
        }

        glfwSwapBuffers(m_window);
        glfwPollEvents();
    }
}

void App::shutdown()
{
    m_grid.shutdown();
    m_points.shutdown();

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
    App* app = reinterpret_cast<App*>(glfwGetWindowUserPointer(window));
    if (app)
    {
        app->handleResize(width, height);
    }
}

void App::cursorPosCallback(GLFWwindow* window, double xpos, double ypos)
{
    App* app = reinterpret_cast<App*>(glfwGetWindowUserPointer(window));
    if (app)
    {
        app->m_mouse.onCursorPos(window, xpos, ypos);
    }
}

void App::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
    App* app = reinterpret_cast<App*>(glfwGetWindowUserPointer(window));
    if (app)
    {
        app->m_mouse.onMouseButton(window, button, action, mods);
    }
}

void App::handleResize(int width, int height)
{
    m_grid.setViewport(width, height);
    m_points.setViewport(width, height);
    m_mouse.setViewport(width, height);
}
