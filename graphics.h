#ifndef GRAPHICS_H // защита типа от двойного подключения вроде, типа если этот файл еще не подключали, подключи и запомни 
#define GRAPHICS_H

#include "globals.h" // из глобалс переменные и объявление этих функций

inline void drawText(const Text& text) // текст рисует по центру точки указанной
{   // сколько места текст займет измеряю(ширина и высота в пикселях написаны)
    const Vector2 dimensions = MeasureTextEx(*text.font, text.str.c_str(), text.size * screenScale, text.spacing);
    // позиция задана долями (0.5 это середина), и в пикслеи перевожу
    // и сдвигаем на половину размера текста чтобы он по центру был
    const Vector2 pos = {
        (text.position.x * screenSize.x) - 0.5f * dimensions.x,
        (text.position.y * screenSize.y) - 0.5f * dimensions.y
    };
    // текст рисуем
    DrawTextEx(*text.font, text.str.c_str(), pos, dimensions.y, text.spacing, text.color);
}
// считает размеры, зависящие от размера окна (вызывается один раз при старте)
inline void InitGraphics()
{
    screenSize.x = static_cast<float>(GetScreenWidth()); // ширина окна
    screenSize.y = static_cast<float>(GetScreenHeight()); // высота окна
    screenScale = std::min(screenSize.x, screenSize.y) / SCREEN_SCALE_DIVISOR;
    keySize = unscaledKeySize * screenScale;
}

inline void drawMenu() // рисует экран меню
{   // квадратный логотип и его сторона это меньшая сторона окна
    float size = std::min(screenSize.x, screenSize.y);
    Vector2 pos = { // левый верхний угол логотипа, чтобы он в центр встал
        (screenSize.x - size) * 0.5f,
        (screenSize.y - size) * 0.5f
    };
    drawTexture(logotypeTexture, pos, size); // логотип
    drawText(menuText); // "Press ENTER to start"
}

inline void drawScore() // рисует счет и комбо внизу экрана игры
{
    Text scoreText = {
        "Score: " + std::to_string(score), // score: +число
        WHITE,                             // цвет
        &defaultFont,                      // шрифт
        32.0f,                             // размер
        3.0f,                              // расстояние между буквами
        { 0.2f, 0.9f }                     // позиция: 20% слева, 90% сверху
    };
    drawText(scoreText);
    Text comboText = {
        "Combo: " + std::to_string(combo),
        WHITE,
        &defaultFont,
        32.0f,
        3.0f,
        { 0.8f, 0.9f } // справа внизу
    };
    drawText(comboText);
}

inline void drawFretboard() // рисует гриф, т.е. 4 вертикальные струны и горизонтальную линию бридж
{
    const float xOffset = screenSize.x / 2.0f - 2.0f * keySize; // левый край грифа, центр экрана минус ширина двух нот
    const float yLimit = screenSize.y * bridgeOffset; // высота линии бриджа, т.е. 90% экрана

    // скорость движения нот такая же как у нот в drawkeys, чтобы полосы вместе с ними ехали
    const float movementSpeed = keySize / static_cast<float>(reactionEpsilon * 2);
    // сколько мс прошло с начала трека
    const long long currentTime = dtmsSince(startTime);

    // номер первой полосы которая еще не проехала бридж
    int bar = static_cast<int>(currentTime / barsDistance);

    // рисуем полосы снизу вверх пока не дойдем до верха экрана
    while (true) {
        const float barTime = bar * barsDistance; // в какой момент трека эта полоса на бридже
        const float y = yLimit - (barTime - currentTime) * movementSpeed; // где она сейчас на экране
        
        if (y < 0.0f) { // полоса выше экрана = дальше рисовать нечего
            break;
        }
        if (y <= yLimit) {
            DrawLineEx({xOffset, y}, {xOffset + 4.0f * keySize, y}, barsWidth, GRAY);
        }
        bar++;
    }
    
    for (int i = 0; i < 4; ++i) { // 4 струны, каждая по центру своей полосы
        const float stringX = xOffset + i * keySize + keySize * 0.5f;
        DrawLineEx({ stringX, 0 }, { stringX, yLimit }, stringWidth, WHITE);
    }
    // линия бриджа и сюда должны ноты падать на момент нажатия
    DrawLineEx({ xOffset, yLimit }, { xOffset + 4.0f * keySize, yLimit }, stringWidth, WHITE);
}
// рисует падающие ноты
inline void drawKeys()
{
    const float xOffset = screenSize.x / 2.0f - 2.0f * keySize; // левый край грифа
    const float yLimit = screenSize.y * bridgeOffset; // высота бриджа
    const float movementSpeed = keySize / static_cast<float>(reactionEpsilon * 2);
    const long long currentTime = dtmsSince(startTime);

    for (int i = trackSize - 1; i >= 0; i--) { // с последней ноты к первой чтобы ранние ноты рисовались поврех поздних
        const KeyboardKey type = track[i].type; // какая клавиша 

        if (type == KEY_NULL){ // сыгранные или пропущенные ноты помечены key null - их типа не рисуем
            continue;
        }
         // Сколько мс осталось до момента, когда ноту надо нажать
        const long long timeLeft = track[i].timestamp - currentTime;
        // Чем больше времени осталось, тем выше нота над бриджем будет
        const float y = yLimit - static_cast<float>(timeLeft) * movementSpeed;

        // Если нота выше верха экрана или ниже низа, не тратим время на рисование и дальше идем
        if (y < -keySize || y > screenSize.y) {
            continue;
        }

        // Номер полосы: KEY_ONE (49) это 0, KEY_TWO это 1, KEY_THREE это 2, KEY_FOUR это 3
        const int lane = type - KEY_ONE;
        // X левого края ноты
        const float x = xOffset + static_cast<float>(lane) * keySize;

        // Выбираем картинку по клавише
        Texture2D texture = key1Texture;
        switch (type) {
        case KEY_TWO:
            texture = key2Texture;
            break;
        case KEY_THREE:
            texture = key3Texture;
            break;
        case KEY_FOUR:
            texture = key4Texture;
            break;
        default:
            break; // KEY_ONE это оставляем key1Texture
        }

        // Рисуем ноту и вычитаем половину размера, чтобы центр ноты был на y
        drawTexture(texture, { x, y - keySize * 0.5f }, keySize);
    }
}

inline void drawEndScreen() // рисуем экран результатов
{
    Text resultsText = {
        "Results",
        RED,
        &defaultFont,
        80.0f,
        3.0f,
        { 0.5f, 0.2f } // по центру, 20% сверху
    };
    drawText(resultsText);
    Text scoreText = {
        "Score: " + std::to_string(score),
        WHITE,
        &defaultFont,
        40.0f,
        3.0f,
        { 0.5f, 0.4f }
    };
    drawText(scoreText);

    Text maxComboText = {
        "Max Combo: " + std::to_string(maxCombo), // текст + число
        WHITE, // цвет
        &defaultFont, // шрифт
        32.0f, // размер чуть меньше чем у счета
        3.0f, // расстояние между буквами
        { 0.5f, 0.52f } // по центру и 52% сверху
    };
    drawText(maxComboText);

    Text missesText = {
        "Misses: " + std::to_string(misses),
        WHITE,
        &defaultFont,
        32.0f,
        3.0f,
        { 0.5f, 0.62f } // на 10% ниже экрана
    };
    drawText(missesText);

    drawText(endSubtitle); // надпись где энтер нажимаешь и рестарт делаешь
}

#endif // GRAPHICS_H
