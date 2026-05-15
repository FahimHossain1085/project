#pragma once

#include "algorithm_playback_controller.hpp"
#include "coordinate_input_manager.hpp"
#include "scene.hpp"
#include "comparison_system.hpp"

class AlgorithmVisualizer
{
public:
    void update(float deltaTime,
                Scene& scene,
                AlgorithmComparisonSystem& comparison,
                AlgorithmPlaybackController& playback,
                CoordinateInputManager& inputManager);

private:
    void processRequest(const LineInputRequest& request,
                        Scene& scene,
                        AlgorithmComparisonSystem& comparison,
                        AlgorithmPlaybackController& playback);

    void printSessionInfo(const LineInputRequest& request,
                          const std::vector<Vec2>& ddaPoints,
                          const std::vector<Vec2>& bresPoints) const;
};
