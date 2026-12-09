#ifndef GLOBALS_H // защита от двойного подключения
#define GLOBALS_H

#include <chrono> // время
#include <string>

#include "raylib.h"

// Mechanics
inline std::chrono::steady_clock::time_point startTime; // момент начала трека
inline constexpr long long reactionEpsilon = 120; // ms; 240ms in total, but 120ms on either end
inline constexpr long long forgivenessEpsilon = 48; // ms
inline constexpr long long trackSpacing = 3000; // ms; buffer on either end of the track
inline size_t score = 0, combo = 0, maxCombo = 0, misses = 0; // очки, текущее комбо, рекорд комбо, промахи

struct Pick { // одна нота: какую клавишу нажать и когда
    KeyboardKey type; // клавиша и после игры становится KEY_NULL
    long long timestamp; // через ск мс от начала трека ее нажать
};

inline const size_t track1Size = 88; // исходный трек 88 нот и он НЕ меняется во время игры
inline Pick track1[track1Size] = {
    { static_cast<KeyboardKey>(49), 0 }, { static_cast<KeyboardKey>(50), 409 }, { static_cast<KeyboardKey>(51), 818 }, { static_cast<KeyboardKey>(52), 1227 }, { static_cast<KeyboardKey>(49), 1909 }, { static_cast<KeyboardKey>(49), 2182 }, { static_cast<KeyboardKey>(50), 2591 }, { static_cast<KeyboardKey>(50), 2864 }, { static_cast<KeyboardKey>(51), 3272 }, { static_cast<KeyboardKey>(51), 3545 }, { static_cast<KeyboardKey>(52), 4091 }, { static_cast<KeyboardKey>(49), 4909 }, { static_cast<KeyboardKey>(49), 5182 }, { static_cast<KeyboardKey>(50), 5591 }, { static_cast<KeyboardKey>(50), 5864 }, { static_cast<KeyboardKey>(51), 6273 }, { static_cast<KeyboardKey>(51), 6546 }, { static_cast<KeyboardKey>(52), 6955 }, { static_cast<KeyboardKey>(51), 7364 }, { static_cast<KeyboardKey>(50), 7773 }, { static_cast<KeyboardKey>(49), 8045 }, { static_cast<KeyboardKey>(49), 8182 }, { static_cast<KeyboardKey>(49), 8318 }, { static_cast<KeyboardKey>(50), 8591 }, { static_cast<KeyboardKey>(50), 8727 }, { static_cast<KeyboardKey>(50), 8864 }, { static_cast<KeyboardKey>(51), 9136 }, { static_cast<KeyboardKey>(51), 9273 }, { static_cast<KeyboardKey>(51), 9409 }, { static_cast<KeyboardKey>(52), 9682 }, { static_cast<KeyboardKey>(49), 10364 }, { static_cast<KeyboardKey>(49), 10500 }, { static_cast<KeyboardKey>(49), 10636 }, { static_cast<KeyboardKey>(50), 10909 }, { static_cast<KeyboardKey>(50), 11045 }, { static_cast<KeyboardKey>(50), 11181 }, { static_cast<KeyboardKey>(51), 11454 }, { static_cast<KeyboardKey>(51), 11590 }, { static_cast<KeyboardKey>(51), 11727 }, { static_cast<KeyboardKey>(52), 12000 }, { static_cast<KeyboardKey>(49), 12818 }, { static_cast<KeyboardKey>(49), 12955 }, { static_cast<KeyboardKey>(49), 13091 }, { static_cast<KeyboardKey>(50), 13364 }, { static_cast<KeyboardKey>(50), 13500 }, { static_cast<KeyboardKey>(50), 13637 }, { static_cast<KeyboardKey>(51), 13909 }, { static_cast<KeyboardKey>(51), 14046 }, { static_cast<KeyboardKey>(51), 14182 }, { static_cast<KeyboardKey>(52), 14454 }, { static_cast<KeyboardKey>(52), 14591 }, { static_cast<KeyboardKey>(52), 14727 }, { static_cast<KeyboardKey>(51), 15000 }, { static_cast<KeyboardKey>(51), 15136 }, { static_cast<KeyboardKey>(51), 15272 }, { static_cast<KeyboardKey>(52), 15545 }, { static_cast<KeyboardKey>(52), 15682 }, { static_cast<KeyboardKey>(52), 15818 }, { static_cast<KeyboardKey>(51), 16091 }, { static_cast<KeyboardKey>(51), 16227 }, { static_cast<KeyboardKey>(51), 16363 }, { static_cast<KeyboardKey>(52), 16637 }, { static_cast<KeyboardKey>(52), 16773 }, { static_cast<KeyboardKey>(52), 16909 }, { static_cast<KeyboardKey>(49), 17182 }, { static_cast<KeyboardKey>(49), 17318 }, { static_cast<KeyboardKey>(49), 17455 }, { static_cast<KeyboardKey>(50), 17727 }, { static_cast<KeyboardKey>(50), 17864 }, { static_cast<KeyboardKey>(50), 18000 }, { static_cast<KeyboardKey>(51), 18273 }, { static_cast<KeyboardKey>(51), 18409 }, { static_cast<KeyboardKey>(51), 18545 }, { static_cast<KeyboardKey>(52), 18818 }, { static_cast<KeyboardKey>(52), 18955 }, { static_cast<KeyboardKey>(52), 19091 }, { static_cast<KeyboardKey>(51), 19363 }, { static_cast<KeyboardKey>(51), 19500 }, { static_cast<KeyboardKey>(51), 19636 }, { static_cast<KeyboardKey>(52), 19908 }, { static_cast<KeyboardKey>(52), 20044 }, { static_cast<KeyboardKey>(52), 20181 }, { static_cast<KeyboardKey>(51), 20454 }, { static_cast<KeyboardKey>(51), 20591 }, { static_cast<KeyboardKey>(51), 20727 }, { static_cast<KeyboardKey>(52), 20999 }, { static_cast<KeyboardKey>(52), 21272 }, { static_cast<KeyboardKey>(52), 21545 }
};

inline Pick* track; // рабочая копия трека, которую мы типа портим во время игры
inline size_t trackSize; // ск нот в рабочей копии

// UI
inline constexpr float SCREEN_SCALE_DIVISOR = 700.0f; // базовый размер экрана
inline float unscaledKeySize = 80.0f; // размер ноты при этом экране
inline float bridgeOffset = 0.9f; // бридж на 90% высоты экрана
inline float stringWidth = 3.0f; // толщина струн
inline float barsDistance = 517.0f / 2.0f; // ms между горизонтальными полосами на грифе
inline float barsWidth = 2.0f; // толщина горизантальных полос

inline Vector2 screenSize; // размер окна в пикселях (x-ширина,y-высота)
inline float screenScale; // коэффициент масштаба 
inline float keySize; // размер ноты в пикселях после масштабирования

// Text
inline Font defaultFont; // основной шрифт игры

struct Text { // все что нужно чтобы нарисовать надпись
    std::string str; // сама строка
    Color color = WHITE; // цвет (по умолчанию белый почему-то)

    Font* font = &defaultFont; // указатель на шрифт
    float size = 32.0f; // размер букв
    float spacing = 2.0f; // расстояние между буквами

    Vector2 position = { 0.5f, 0.5f }; // 0.5 0.5 это вроде центр
};

Text menuText = { // надпись в меню
    "Press Enter to Start",
    WHITE,
    &defaultFont,
    40.0f,
    4.0f,
    { 0.5f, 0.85f }
};

Text endSubtitle = { // надпись внизу экрана результатов
    "Press Enter to Restart",
    WHITE,
    &defaultFont,
    40.0f,
    4.0f,
    { 0.5f, 0.85f }
};

// Textures
inline Texture2D key1Texture, key2Texture, key3Texture, key4Texture; // картинки нет
inline Texture2D logotypeTexture; // логотип для меню

// Sounds
inline Sound key1Sound, key2Sound, key3Sound, key4Sound, keyMissSound; // звуки клавиш и ошибки

// Program State
inline enum ProgramState { // какой экран сейчас показывается
    menuState,      // меню
    playingState,   // игра
    endState        // резы
} programState = menuState; // при запуске показывает меню

// track.h
inline void loadTrack();
inline void unloadTrack();
inline void resetGame(); // возвращает ноты и обнуляет стату для новой игры
inline bool isValidStroke(KeyboardKey key, long long ms);
inline void registerKeyPress(unsigned int key);
inline void checkForLateKeys();

// graphics.h
inline void drawText(const Text& text);
inline void InitGraphics();
inline void drawMenu();
inline void drawScore();
inline void drawFretboard();
inline void drawKeys();
inline void drawEndScreen();

// assets.h
void loadImages();
void unloadImages();
void drawTexture(const Texture2D& texture, Vector2 pos, float size);
void drawTexture(const Texture2D& texture, Vector2 pos, Vector2 size);
void loadSounds();
void unloadSounds();
void play(const Sound& sound);
void stop(const Sound& sound);
void loadFonts();
void unloadFonts();

// Utility
inline long long dtmsSince(const std::chrono::time_point<std::chrono::steady_clock> t) // ск мс прошло с момента определенного до нынешнего
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t).count();
}

#endif // GLOBALS_H
