/**
 * @file Sdl.cpp
 * @brief Implementation de la classe Sdl.
 */
#include "Sdl.h"

#include <stdexcept>

int Sdl::instances_ = 0;

Sdl::Sdl(const std::string &title, int width, int height, int x, int y)
    : window_(NULL), renderer_(NULL), texture_(NULL), frame_(width, height), changed_(true), counted_(false)
{
    try
    {
        open(title, x, y);
    }
    catch (...)
    {
        close();
        throw;
    }
}

Sdl::~Sdl()
{
    close();
}

std::string Sdl::errorMessage(const std::string &what)
{
    return "SDL : " + what + " (" + SDL_GetError() + ")";
}

void Sdl::open(const std::string &title, int x, int y)
{
    if (frame_.width() <= 0 || frame_.height() <= 0)
    {
        throw std::runtime_error("SDL : la taille de la fenetre doit etre strictement positive");
    }
    if (instances_ == 0 && !SDL_Init(SDL_INIT_VIDEO))
    {
        throw std::runtime_error(errorMessage("initialisation impossible"));
    }
    ++instances_;
    counted_ = true;
    window_ = SDL_CreateWindow(title.c_str(), frame_.width(), frame_.height(), 0);
    if (window_ == NULL)
    {
        throw std::runtime_error(errorMessage("creation de la fenetre impossible"));
    }
    SDL_SetWindowPosition(window_, x, y);
    renderer_ = SDL_CreateRenderer(window_, NULL);
    if (renderer_ == NULL)
    {
        throw std::runtime_error(errorMessage("creation du moteur de dessin impossible"));
    }
    texture_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC,
        frame_.width(), frame_.height());
    if (texture_ == NULL)
    {
        throw std::runtime_error(errorMessage("creation de la texture impossible"));
    }
}

void Sdl::close()
{
    if (texture_ != NULL)
    {
        SDL_DestroyTexture(texture_);
        texture_ = NULL;
    }
    if (renderer_ != NULL)
    {
        SDL_DestroyRenderer(renderer_);
        renderer_ = NULL;
    }
    if (window_ != NULL)
    {
        SDL_DestroyWindow(window_);
        window_ = NULL;
    }
    if (counted_)
    {
        counted_ = false;
        --instances_;
        if (instances_ == 0)
        {
            SDL_Quit();
        }
    }
}

void Sdl::clear(const Color &color)
{
    frame_.fill(color);
    changed_ = true;
}

void Sdl::draw(const Bitmap &bitmap, int x, int y)
{
    frame_.blit(bitmap, x, y);
    changed_ = true;
}

void Sdl::present()
{
    if (changed_)
    {
        if (!SDL_UpdateTexture(texture_, NULL, frame_.data(), frame_.pitch()))
        {
            throw std::runtime_error(errorMessage("mise a jour de la texture impossible"));
        }
        changed_ = false;
    }
    SDL_RenderClear(renderer_);
    SDL_RenderTexture(renderer_, texture_, NULL, NULL);
    SDL_RenderPresent(renderer_);
}

bool Sdl::pollEvents()
{
    bool keepGoing = true;
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED)
        {
            keepGoing = false;
        }
        else if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
        {
            keepGoing = false;
        }
    }
    return keepGoing;
}

void Sdl::delay(unsigned int milliseconds)
{
    SDL_Delay(milliseconds);
}
