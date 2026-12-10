#include "raylib.h" // грузит окна графику звуки и тд крч

#include "assets.h" // папка ассетс крч и внизу пон по названию
#include "globals.h"
#include "graphics.h"
#include "track.h"

void update() // логика игры, инпут там, таймеры всякие и тд
{
    switch (programState) { // короче это типа if, тут от условия завсит как игра дальше пойдет
    case menuState:
        if (IsKeyPressed(KEY_ENTER)) {
        programState = playingState; // обратно на гейм скрин переходит
        // через 3 секунды появится трек (trackSpacing)
        startTime = std::chrono::steady_clock::now() + std::chrono::milliseconds(trackSpacing);
        }
        break;
    case playingState:
        for (int key = KEY_ONE; key <= KEY_FOUR; key++) {
            if (IsKeyPressed(key))
                registerKeyPress(key); // здесь чекает типа здесь hit or miss было
        }
        // если поздно нажали, то тоже miss
        checkForLateKeys();

        if (dtmsSince(startTime) > track[trackSize - 1].timestamp + trackSpacing) { // если одну ноту пропустят, то трек заканчивается(проигрывает крч)
            programState = endState; // трек закончился и показываем результат
        }

        break;
    case endState:
        if (IsKeyPressed(KEY_ENTER)) { // после того как резы выйдут, на ENTER нажмут и обратно на мейн скрин пойдет
            programState = menuState;
            resetGame(); // готовим ноты и статистику к следующей игре
        }
        break;
    }
}

void draw() // рисует действующий скрин
{
    switch (programState) {
    case menuState:
        drawMenu(); // лого и "Press ENTER to start"
        break;
    case playingState:
        drawFretboard(); // струни и линии вот эти
        drawKeys(); // падающие ноты
        drawScore(); // счет и комбо внизу выходит
        break;
    case endState:
        drawEndScreen(); // результаты выходит, ск набрал комбо там и тд
        break;
    }
}

int main()
{
    SetConfigFlags(FLAG_VSYNC_HINT); // кадры с монитором синхронизируются (типа картинка рваться не будет)
    InitWindow(1280, 720, "Rockstar"); // окно на 1280 на 720 открывается
    SetTargetFPS(60); // игра на 60 кадров в секунду
    HideCursor(); // прячем курсор мыши

    InitAudioDevice(); // звук включается
    InitGraphics(); // размер экрана и размер нот расчитывается
    loadImages(); // текстуры из даты сюда
    loadSounds(); // звуки из даты
    loadFonts(); // шрифт из даты
    loadTrack(); // ноты копируются в рабочий массив

    while (!WindowShouldClose()) { // главный цикл игры идет здесь, т.е. каждый кадр будет крутиться пока окно не закроют(Esc или крестиком)
        update(); // 1)сначала логика прогонятся

        BeginDrawing(); // 2)потом кадр сам начинает рисоваться

        ClearBackground(BLACK); // кадр черным заливается 
        draw(); // рисуется текущий экран(че там по логике было то)

        EndDrawing(); // показывается уже готовый кадр на экране
    }
    // потом все что загрузили освобождаем в обратном порядке
    unloadTrack();
    unloadFonts();
    unloadSounds();
    unloadImages();
    CloseAudioDevice();
    CloseWindow();

    return 0; 
}
