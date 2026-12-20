#ifndef CALENDAR_DIGITCHANGER_H
#define CALENDAR_DIGITCHANGER_H
#include "TextureButton.h"

typedef struct {
    TextureButton increaseValue;
    TextField digitDisplay;
    TextureButton decreaseValue;
    int value;
    bool hasChanged;
}DigitChanger;

void InitDigitChanger(DigitChanger* digitChanger, Font* font, float fontSize, Rectangle posSize, Texture2D* increaseTxtr, Texture2D* decreaseTxtr, int startValue);
void DrawDigitChanger(DigitChanger* digitChanger);
void UpdateDigitChanger(DigitChanger* digitChanger, Vector2 mousePosition);
void SetValueForDigitChanger(DigitChanger* digitChanger, int value);
bool HasIDigitChangerChangeValue(DigitChanger* digitChanger);

#endif //CALENDAR_DIGITCHANGER_H
