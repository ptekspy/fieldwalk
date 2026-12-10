#include "window.hpp"
#include <stdexcept>

namespace field {
static std::runtime_error sdlError(const char* operation) {
    return std::runtime_error(std::string(operation) + ": " + SDL_GetError());
}
Video::Video() {
    SDL_SetHintWithPriority(SDL_HINT_FRAMEBUFFER_ACCELERATION, "0", SDL_HINT_OVERRIDE);
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) throw sdlError("SDL_Init");
}
Video::~Video() {
    SDL_Quit();
}
Window::Window(int width, int height) {
    window_.reset(SDL_CreateWindow("Fieldwalk | WASD: walk | arrows: look | click: mouse",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE));
    if (!window_) throw sdlError("Open window");
    SDL_SetWindowMinimumSize(window_.get(), 320, 180);
    focused_ = (SDL_GetWindowFlags(window_.get()) & SDL_WINDOW_INPUT_FOCUS) != 0;
}
void Window::capture(bool enabled) {
    if (SDL_SetRelativeMouseMode(enabled ? SDL_TRUE : SDL_FALSE) == 0) {
        captured_ = enabled;
        SDL_GetRelativeMouseState(nullptr, nullptr);
    }
}
void Window::keyboardEvent(const SDL_KeyboardEvent& key, Events& events) {
    if (key.repeat) return;
    switch (key.keysym.sym) {
        case SDLK_ESCAPE:
            if (captured_) capture(false);
            else events.quit = true;
            break;
        case SDLK_q:
            events.quit = true;
            break;
        default:
            break;
    }
}
void Window::windowEvent(const SDL_WindowEvent& event) {
    if (event.event == SDL_WINDOWEVENT_FOCUS_GAINED) focused_ = true;
    if (event.event == SDL_WINDOWEVENT_FOCUS_LOST) {
        focused_ = false;
        if (captured_) capture(false);
    }
}
Events Window::poll() {
    Events result;
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                result.quit = true;
                break;
            case SDL_WINDOWEVENT:
                windowEvent(event.window);
                break;
            case SDL_KEYDOWN:
                keyboardEvent(event.key, result);
                break;
            case SDL_MOUSEBUTTONDOWN:
                if (focused_ && event.button.button == SDL_BUTTON_LEFT) capture(true);
                break;
            case SDL_MOUSEMOTION:
                if (focused_ && captured_) {
                    result.lookX += event.motion.xrel * .0024f;
                    result.lookY -= event.motion.yrel * .0024f;
                }
                break;
        }
    }
    return result;
}
Input Window::movement() const {
    if (!focused_) return {};
    const Uint8* keys = SDL_GetKeyboardState(nullptr);
    Input state;
    state.forward = keys[SDL_SCANCODE_W] - keys[SDL_SCANCODE_S];
    state.sideways = keys[SDL_SCANCODE_D] - keys[SDL_SCANCODE_A];
    state.turn = keys[SDL_SCANCODE_RIGHT] - keys[SDL_SCANCODE_LEFT];
    state.tilt = keys[SDL_SCANCODE_UP] - keys[SDL_SCANCODE_DOWN];
    return state;
}
void Window::present(const Frame& frame) {
    SDL_Surface* screen = SDL_GetWindowSurface(window_.get());
    if (!screen) throw sdlError("Get window surface");
    if (!source_) {
        source_.reset(SDL_CreateRGBSurfaceWithFormatFrom(
            const_cast<std::uint32_t*>(frame.data()), frame.width(), frame.height(),
            32, frame.width() * 4, SDL_PIXELFORMAT_ARGB8888));
        if (!source_) throw sdlError("Wrap CPU framebuffer");
        SDL_SetSurfaceBlendMode(source_.get(), SDL_BLENDMODE_NONE);
    }
    // SDL's scaled blitter needs matching colour formats on some window systems.
    if (!converted_ || converted_->format->format != screen->format->format) {
        converted_.reset(SDL_CreateRGBSurfaceWithFormat(0, frame.width(), frame.height(),
            screen->format->BitsPerPixel, screen->format->format));
        if (!converted_) throw sdlError("Allocate presentation surface");
    }
    if (SDL_BlitSurface(source_.get(), nullptr, converted_.get(), nullptr) != 0) {
        throw sdlError("Convert framebuffer");
    }
    float scale = std::min(float(screen->w) / frame.width(), float(screen->h) / frame.height());
    int width = std::max(1, int(frame.width() * scale));
    int height = std::max(1, int(frame.height() * scale));
    SDL_Rect target{(screen->w - width) / 2, (screen->h - height) / 2, width, height};
    if (width != screen->w || height != screen->h) SDL_FillRect(screen, nullptr, 0);
    if (SDL_BlitScaled(converted_.get(), nullptr, screen, &target) != 0) {
        throw sdlError("Scale framebuffer");
    }
    if (SDL_UpdateWindowSurface(window_.get()) != 0) throw sdlError("Present frame");
}
void Window::setTitle(const std::string& title) {
    SDL_SetWindowTitle(window_.get(), title.c_str());
}
}
