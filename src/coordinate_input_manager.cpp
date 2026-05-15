#include "coordinate_input_manager.hpp"

#include <iostream>
#include <sstream>

CoordinateInputManager::~CoordinateInputManager()
{
    stop();
}

void CoordinateInputManager::start()
{
    if (m_state->running.load())
    {
        return;
    }

    m_state->running.store(true);
    m_thread = std::thread(&CoordinateInputManager::run, this);
    m_thread.detach();
}

void CoordinateInputManager::stop()
{
    m_state->running.store(false);
}

bool CoordinateInputManager::pollRequest(LineInputRequest& outRequest)
{
    std::lock_guard<std::mutex> lock(m_state->mutex);
    if (m_state->queue.empty())
    {
        return false;
    }

    outRequest = m_state->queue.front();
    m_state->queue.erase(m_state->queue.begin());
    return true;
}

void CoordinateInputManager::run()
{
    std::shared_ptr<State> state = m_state;
    std::cout << "\n[Console] Line input enabled. Enter coordinates anytime.\n";
    std::cout << "[Console] Type 'q' at any prompt to stop console input.\n\n";

    while (state->running.load())
    {
        LineInputRequest request;
        bool quitRequested = false;

        if (!readFloat("Enter x1: ", request.start.x, quitRequested))
        {
            if (quitRequested)
            {
                break;
            }
            continue;
        }
        if (!readFloat("Enter y1: ", request.start.y, quitRequested))
        {
            if (quitRequested)
            {
                break;
            }
            continue;
        }
        if (!readFloat("Enter x2: ", request.end.x, quitRequested))
        {
            if (quitRequested)
            {
                break;
            }
            continue;
        }
        if (!readFloat("Enter y2: ", request.end.y, quitRequested))
        {
            if (quitRequested)
            {
                break;
            }
            continue;
        }
        if (!readMode(request.mode, quitRequested))
        {
            if (quitRequested)
            {
                break;
            }
            continue;
        }

        pushRequest(request);
        std::cout << "[Console] Input received. Enter another line to continue.\n\n";
    }

    state->running.store(false);
    std::cout << "[Console] Line input stopped.\n";
}

bool CoordinateInputManager::readFloat(const char* prompt, float& value, bool& quitRequested)
{
    while (m_state->running.load())
    {
        std::cout << prompt << std::flush;

        std::string line;
        if (!std::getline(std::cin, line))
        {
            quitRequested = true;
            return false;
        }

        if (!line.empty() && (line[0] == 'q' || line[0] == 'Q'))
        {
            quitRequested = true;
            return false;
        }

        std::stringstream parser(line);
        float parsed = 0.0f;
        if (parser >> parsed)
        {
            value = parsed;
            return true;
        }

        std::cout << "[Console] Invalid number. Please try again.\n";
    }

    quitRequested = true;
    return false;
}

bool CoordinateInputManager::readMode(LineInputRequest::Mode& mode, bool& quitRequested)
{
    while (m_state->running.load())
    {
        std::cout << "Choose algorithm (1 = DDA, 2 = Bresenham, 3 = Compare): " << std::flush;

        std::string line;
        if (!std::getline(std::cin, line))
        {
            quitRequested = true;
            return false;
        }

        if (!line.empty() && (line[0] == 'q' || line[0] == 'Q'))
        {
            quitRequested = true;
            return false;
        }

        std::stringstream parser(line);
        int choice = 0;
        if (parser >> choice)
        {
            if (choice == 1)
            {
                mode = LineInputRequest::Mode::DDA;
                return true;
            }
            if (choice == 2)
            {
                mode = LineInputRequest::Mode::Bresenham;
                return true;
            }
            if (choice == 3)
            {
                mode = LineInputRequest::Mode::Compare;
                return true;
            }
        }

        std::cout << "[Console] Invalid selection. Enter 1, 2, or 3.\n";
    }

    quitRequested = true;
    return false;
}

void CoordinateInputManager::pushRequest(const LineInputRequest& request)
{
    std::lock_guard<std::mutex> lock(m_state->mutex);
    m_state->queue.push_back(request);
}
