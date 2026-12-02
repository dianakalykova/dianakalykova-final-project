#include "raylib.h" // грузит окна графику звуки и тд крч

#include "assets.h" // папка ассетс крч и внизу пон по названию
#include "globals.h"
#include "graphics.h"
#include "track.h"

void update() // логика игры, инпут там, таймеры всякие и тд
{
    switch (programState) { // короче типа if, тут от условия завсит как игра дальше пойдет
    case menuState:
        if (IsKeyPressed(KEY_ENTER)) {
        programState = playingState;
        startTime = std::chrono::steady_clock::now() + std::chrono::milliseconds(trackSpacing);
        }
        break;
    case playingState:
        for (int key = KEY_ONE; key <= KEY_FOUR; key++) {
            if (IsKeyPressed(key))
                registerKeyPress(key);
        }

        checkForLateKeys();

        if (dtmsSince(startTime) > track[trackSize - 1].timestamp + trackSpacing) {
            // TODO
        }

        break;
    case endState:
        if (IsKeyPressed(KEY_ENTER)) {
            programState = menuState;
            // TODO
        }
        break;
    }
}

void draw()
{
    switch (programState) {
    case menuState:
        drawMenu();
        break;
    case playingState:
        drawFretboard();
        drawKeys();
        drawScore();
        break;
    case endState:
        drawEndScreen();
        break;
    }
}

int main()
{
    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(1280, 720, "Rockstar");
    SetTargetFPS(60);
    HideCursor();

    InitAudioDevice();
    InitGraphics();
    loadImages();
    loadSounds();
    loadFonts();
    loadTrack();

    while (!WindowShouldClose()) {
        update();

        BeginDrawing();

        ClearBackground(BLACK);
        draw();

        EndDrawing();
    }

    unloadTrack();
    unloadFonts();
    unloadSounds();
    unloadImages();
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
