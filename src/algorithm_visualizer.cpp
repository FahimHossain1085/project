#include "algorithm_visualizer.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>

void AlgorithmVisualizer::update(float deltaTime,
                                 Scene& scene,
                                 AlgorithmComparisonSystem& comparison,
                                 AlgorithmPlaybackController& playback,
                                 CoordinateInputManager& inputManager)
{
    LineInputRequest request;
    while (inputManager.pollRequest(request))
    {
        processRequest(request, scene, comparison, playback);
    }

    playback.update(deltaTime);

    if (playback.enabled())
    {
        comparison.setPointLimit(static_cast<int>(playback.renderCount()));
    }
    else
    {
        comparison.clearPointLimit();
    }
}

void AlgorithmVisualizer::processRequest(const LineInputRequest& request,
                                         Scene& scene,
                                         AlgorithmComparisonSystem& comparison,
                                         AlgorithmPlaybackController& playback)
{
    scene.setLineStartEnd(request.start, request.end);

    if (request.mode == LineInputRequest::Mode::Compare)
    {
        scene.setAlgorithm(Scene::Algorithm::DDA);
        if (!scene.compareMode())
        {
            scene.toggleCompareMode();
        }
    }
    else
    {
        if (scene.compareMode())
        {
            scene.toggleCompareMode();
        }

        if (request.mode == LineInputRequest::Mode::Bresenham)
        {
            scene.setAlgorithm(Scene::Algorithm::Bresenham);
        }
        else
        {
            scene.setAlgorithm(Scene::Algorithm::DDA);
        }
    }

    std::vector<Vec2> ddaPoints = DdaLine::generate(request.start, request.end);
    std::vector<Vec2> bresPoints = BresenhamLine::generate(request.start, request.end);

    std::size_t total = 0;
    if (request.mode == LineInputRequest::Mode::Compare)
    {
        total = std::max(ddaPoints.size(), bresPoints.size());
    }
    else if (request.mode == LineInputRequest::Mode::Bresenham)
    {
        total = bresPoints.size();
    }
    else
    {
        total = ddaPoints.size();
    }

    playback.reset(total);
    comparison.clearPointLimit();

    printSessionInfo(request, ddaPoints, bresPoints);

    std::cout << "[Playback] SPACE = next point | ENTER = toggle auto-play | R = reset" << std::endl;
}

void AlgorithmVisualizer::printSessionInfo(const LineInputRequest& request,
                                           const std::vector<Vec2>& ddaPoints,
                                           const std::vector<Vec2>& bresPoints) const
{
    const float dx = request.end.x - request.start.x;
    const float dy = request.end.y - request.start.y;
    const bool vertical = std::abs(dx) < 0.0001f;

    std::cout << "\n=== Algorithm Session ===\n";
    std::cout << "Start: (" << request.start.x << ", " << request.start.y << ")\n";
    std::cout << "End:   (" << request.end.x << ", " << request.end.y << ")\n";
    std::cout << "dx = " << dx << " | dy = " << dy << " | slope = ";
    if (vertical)
    {
        std::cout << "inf";
    }
    else
    {
        std::cout << std::fixed << std::setprecision(3) << (dy / dx);
    }
    std::cout << "\n";

    if (request.mode == LineInputRequest::Mode::DDA)
    {
        std::cout << "Selected: DDA (floating-point increments)\n";
        std::cout << "Total points: " << ddaPoints.size() << "\n";
    }
    else if (request.mode == LineInputRequest::Mode::Bresenham)
    {
        std::cout << "Selected: Bresenham (integer decision)\n";
        std::cout << "Total points: " << bresPoints.size() << "\n";
    }
    else
    {
        std::cout << "Selected: Compare DDA vs Bresenham\n";
        std::cout << "Total points: DDA " << ddaPoints.size()
                  << " | Bresenham " << bresPoints.size() << "\n";
    }

    std::cout << "Why Bresenham is efficient: only integer adds and compares per step.\n";
    std::cout << "DDA uses floating-point increments and rounding each step.\n";

    auto printPoints = [](const char* title, const std::vector<Vec2>& points)
    {
        std::cout << "\n" << title << "\n";
        for (const Vec2& p : points)
        {
            std::cout << "(" << static_cast<int>(std::round(p.x))
                      << ", " << static_cast<int>(std::round(p.y)) << ")\n";
        }
    };

    if (request.mode == LineInputRequest::Mode::DDA)
    {
        printPoints("DDA Points:", ddaPoints);
    }
    else if (request.mode == LineInputRequest::Mode::Bresenham)
    {
        printPoints("Bresenham Points:", bresPoints);
    }
    else
    {
        printPoints("DDA Points:", ddaPoints);
        printPoints("Bresenham Points:", bresPoints);
    }

    std::cout << "\nRasterization note: each grid point corresponds to a pixel center.\n";
    std::cout << "Plotting these points in order forms the visible line on screen.\n\n";
}
