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

    GridSettings gridSettings;
    gridSettings.halfSize = 50;
    gridSettings.minorStep = 1;
    gridSettings.majorStep = 5;
    gridSettings.originSize = 3;
    m_grid.setSettings(gridSettings);

    m_labelPoints = m_labels.buildAxisLabels(0.96f, 0.06f);
    m_renderer.setTheme(m_theme);
    m_renderer.setLabelPoints(m_labelPoints);

    m_help.printStartup();
    m_help.updateWindowTitle(m_window, m_scene, m_mouse, m_input);

    m_consoleInput.start();

    return true;
}

void App::run()
{
    Mat3 view = Mat3::identity();

    double lastTime = glfwGetTime();
    while (!glfwWindowShouldClose(m_window))
    {
        double now = glfwGetTime();
        float deltaTime = static_cast<float>(now - lastTime);
        lastTime = now;

        m_input.update(m_window, m_scene, m_sceneManager, m_mouse, m_playback);

        if (m_input.consumeHelpRequested())
        {
            m_help.printHelp();
        }

        m_help.updateWindowTitle(m_window, m_scene, m_mouse, m_input);

        m_animation.update(deltaTime, m_sceneManager);
        m_visualizer.update(deltaTime, m_sceneManager);
        m_algorithmVisualizer.update(deltaTime, m_scene, m_comparison, m_playback, m_consoleInput);
        m_circleViz.update(deltaTime, m_scene, m_playback);
        m_comparison.update(deltaTime, m_scene, m_scene.compareMode());

        const Theme& theme = m_renderer.theme();
        glClearColor(theme.clearColor.r, theme.clearColor.g, theme.clearColor.b, theme.clearColor.a);
        glClear(GL_COLOR_BUFFER_BIT);

        Mat3 model = m_scene.modelMatrix();
        Mat3 mvp = Mat3::multiply(view, model);

        m_renderer.render(m_grid, m_points, m_scene, m_sceneManager, m_mouse, m_comparison, m_playback, m_circleViz, view, mvp);

        glfwSwapBuffers(m_window);
        glfwPollEvents();
    }
}

void App::shutdown()
{
    m_consoleInput.stop();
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
