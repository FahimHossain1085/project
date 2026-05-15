#pragma once

#include <atomic>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>
#include "math2d.hpp"

struct LineInputRequest
{
    enum class Mode
    {
        DDA = 1,
        Bresenham = 2,
        Compare = 3
    };

    Vec2 start{0.0f, 0.0f};
    Vec2 end{0.0f, 0.0f};
    Mode mode = Mode::DDA;
};

class CoordinateInputManager
{
public:
    CoordinateInputManager() = default;
    ~CoordinateInputManager();

    void start();
    void stop();

    bool pollRequest(LineInputRequest& outRequest);

private:
    struct State
    {
        std::atomic<bool> running{false};
        std::mutex mutex;
        std::vector<LineInputRequest> queue;
    };

    void run();
    bool readFloat(const char* prompt, float& value, bool& quitRequested);
    bool readMode(LineInputRequest::Mode& mode, bool& quitRequested);
    void pushRequest(const LineInputRequest& request);

    std::shared_ptr<State> m_state = std::make_shared<State>();
    std::thread m_thread;
};
