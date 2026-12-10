#pragma once
#include "../render/renderer.hpp"
#include <SDL2/SDL.h>
#include <memory>
#include <string>

namespace field {
class Video {
public:
    Video();
    ~Video();
    Video(const Video&) = delete;
    Video& operator=(const Video&) = delete;
};
struct Events {
    bool quit = false;
    float lookX = 0;
    float lookY = 0;
};
class Window {
public:
    Window(int width, int height);
    Events poll();
    Input movement() const;
    void present(const Frame& frame);
    void setTitle(const std::string& title);
private:
    using WindowPtr = std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)>;
    using SurfacePtr = std::unique_ptr<SDL_Surface, decltype(&SDL_FreeSurface)>;
    WindowPtr window_{nullptr, SDL_DestroyWindow};
    SurfacePtr source_{nullptr, SDL_FreeSurface};
    SurfacePtr converted_{nullptr, SDL_FreeSurface};
    bool focused_ = false;
    bool captured_ = false;
    void capture(bool enabled);
    void keyboardEvent(const SDL_KeyboardEvent& key, Events& events);
    void windowEvent(const SDL_WindowEvent& event);
};
}
