#ifndef TRACK_H // опять защита от двойного подключения как в график.х
#define TRACK_H

#include "globals.h" // переменные из  глобалс сюда

inline void loadTrack() // загружает трек: копирует ноты и трек1 в новый массив
{
    trackSize = track1Size; // сколько нот в треке (88)
    track = new Pick[trackSize]; // выделяем память под массив нот
    for (int i = 0; i < trackSize; i++) {
        track[i] = track1[i]; // копируем каждую ноту
    }
}

inline void unloadTrack() // освобождает память, выделенную в loadtrack
{
    delete[] track;
}
 // void значит что функция ниче не возвращает, а просто выполняет действие
inline void resetGame() // возвращает ноты и обнуляет стату для новой игры
{
    unloadTrack(); // крч после игры трек "испортился", тк все ноты стали там KEY_NULL, поэтому обнулим лучше
    loadTrack();   // заново копируем все ноты из нетронутого track1
    score = 0;     // обнуляем очки
    combo = 0;     // обнуляем текущее комбо
    maxCombo = 0;  // обнуляем рекорд
    misses = 0;    // обнуляем промахи
}
// проверяем есть ли рядом с моментом ms нота с клавившей key и если есть то помечаем ее сыгранной и true вернется
inline bool isValidStroke(unsigned int key, long long ms)
{
    for (int i = 0; i < trackSize; i++) {
        if (track[i].type == key) { // нота той же клавиши
            // разница во времени меньше 168мс то будет попадание
            if (abs(ms - track[i].timestamp) < reactionEpsilon + forgivenessEpsilon) {
                track[i].type = KEY_NULL; // и вот как раз из графики KEY_NULL помечает ноту сыгранной
                return true;
            }
        }
    }
    return false; // подходящей ноты рядом нет
}

inline void registerKeyPress(unsigned int key) // обрабатывает нажатие клавиши: или попадет или ошибку даст
{
    if (isValidStroke(key, dtmsSince(startTime))) {
        switch (key) { // попадание: будет играть звук своей клавиши
        case KEY_ONE:
            play(key1Sound);
            break;
        case KEY_TWO:
            play(key2Sound);
            break;
        case KEY_THREE:
            play(key3Sound);
            break;
        case KEY_FOUR:
            play(key4Sound);
            break;
        }
        score += 100; // по 100 очков дается за попадание
        combo++; // комбо растет на 1

        if (combo > maxCombo) { // самое большое комбо за игру запоминаем
        maxCombo = combo;
        }
    } else { // ошибка: не та клавиша или рядом нет ноты
        play(keyMissSound); // звук ошибки
        combo = 0;          // комбо сбрасывается
        misses++;           // +1 промах
    }
}

inline void checkForLateKeys() // ищет ноты, которые пролетели мимо бриджа и не были нажаты
{
    const long long ms = dtmsSince(startTime); // текущее время трека
    for (int i = 0; i < trackSize; i++) {
        // нота еще  не сыграна и ее время уже прошло
        if (track[i].type != KEY_NULL && ms > track[i].timestamp) {
            // опоздали больше чем на 168мс и нажать уже нельзя
            if (ms - track[i].timestamp > reactionEpsilon + forgivenessEpsilon) {
                track[i].type = KEY_NULL; // Опять же убираем ноту
                play(keyMissSound); // звук ошибки пушта ноту пропустили
                combo = 0; // комбо обнуляется после miss
                misses++; // то что промахнулись засчитываем
            }
        }
    }
}

#endif // TRACK_H
