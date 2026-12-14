#include <iostream>

#include "src/core/Engine.hpp"
#include "src/utils/Constants.hpp"


Engine::Engine()
    :
    states(),
    input(),
    objects(),
	window(sf::VideoMode({ 1920, 1080 }), "Inkless", sf::State::Fullscreen),
	debugSettings(),
	textures(),
    renderContext{ window, debugSettings, textures } 
    {
        window.setVerticalSyncEnabled(Constants::Window::VSinc);
        window.setFramerateLimit(Constants::Window::maxFps);
    }

void Engine::draw() {
	states.draw(renderContext, objects);
}

void Engine::handleInput() {


	states.handleInput(input, debugSettings);
}

void Engine::update()
{
	states.update(objects, textures);
}

void Engine::run() {
    using std::chrono::high_resolution_clock;
    using std::chrono::duration;

    auto memTime = high_resolution_clock::now();

    double fpsTimer = 0.0;
    int frameCount = 0;

    const double targetFrameTime = 1000.0 / Constants::Window::maxFps;

    states.requestNewState(StateID::InGame);

    while (window.isOpen()) {
        auto currentTime = high_resolution_clock::now();
        duration<double, std::milli> calculationTime = currentTime - memTime;
        memTime = currentTime;

        double frameDelta = calculationTime.count();
        accumulatedTime += frameDelta;

        fpsTimer += frameDelta;
        frameCount++;
        if (fpsTimer >= 1000.0) {
            std::cout << "FPS: " << frameCount << " | Frame Time: " << frameDelta << " ms\n";
            frameCount = 0;
            fpsTimer -= 1000.0;
        }

        window.clear();
        input.update(window);
        handleInput();

        while (accumulatedTime >= targetFrameTime) {
            update();
            accumulatedTime -= targetFrameTime;
        }

        draw();
        window.display();
    }
}