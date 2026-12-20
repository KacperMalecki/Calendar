#include "DigitChanger.h"

static char* GetDigit(int digit);

void InitDigitChanger(DigitChanger* digitChanger, Font* font, float fontSize, Rectangle posSize, Texture2D* increaseTxtr, Texture2D* decreaseTxtr, int startValue) {
    //  decrease button
    Button *bttn = &digitChanger->decreaseValue.button;
    InitTextureButton(&digitChanger->decreaseValue, (Vector2){posSize.x, posSize.y + 40}, bttn->normal, bttn->highlighted, bttn->pressed, decreaseTxtr);
    //  increase button
    bttn = &digitChanger->increaseValue.button;
    InitTextureButton(&digitChanger->increaseValue, (Vector2){posSize.x, posSize.y - 40}, bttn->normal, bttn->highlighted, bttn->pressed, increaseTxtr);
    //  value display
    InitTextField(&digitChanger->digitDisplay, font, GetDigit(digitChanger->value));
    SetDimensionsForTextField(&digitChanger->digitDisplay.setts, (Vector2){posSize.x + 16, posSize.y + 16}, fontSize, TEXT_CENTER);

    if (startValue < 0) {
        startValue = 0;
    }
    else if (startValue > 9) {
        startValue = 9;
    }
    SetValueForDigitChanger(digitChanger, startValue);

    digitChanger->hasChanged = false;
}

void DrawDigitChanger(DigitChanger* digitChanger) {
    DrawTextField(&digitChanger->digitDisplay);
    DrawTextureButton(&digitChanger->decreaseValue);
    DrawTextureButton(&digitChanger->increaseValue);
}

void UpdateDigitChanger(DigitChanger* digitChanger, Vector2 mousePosition) {
    UpdateButton(&digitChanger->increaseValue.button, mousePosition);
    if (WasButtonPressed(&digitChanger->increaseValue.button) && digitChanger->value < 9) {
        digitChanger->value++;
        SetValueForDigitChanger(digitChanger, digitChanger->value);
    }
    UpdateButton(&digitChanger->decreaseValue.button, mousePosition);
    if (WasButtonPressed(&digitChanger->decreaseValue.button) && digitChanger->value > 0) {
        digitChanger->value--;
        SetValueForDigitChanger(digitChanger, digitChanger->value);
    }
}

void SetValueForDigitChanger(DigitChanger* digitChanger, int value) {
    if (value >= 0 && value <= 9) {
        digitChanger->value = value;
        digitChanger->digitDisplay.text = GetDigit(digitChanger->value);
        digitChanger->hasChanged = true;
    }
}

bool HasIDigitChangerChangeValue(DigitChanger* digitChanger) {
    bool result = digitChanger->hasChanged;
    if (result) {
        digitChanger->hasChanged = false;
    }
    return result;
}

static char* GetDigit(int digit) {
    char* result = nullptr;
    switch (digit) {
        case 0:    result = "0";    break;
        case 1:    result = "1";    break;
        case 2:    result = "2";    break;
        case 3:    result = "3";    break;
        case 4:    result = "4";    break;
        case 5:    result = "5";    break;
        case 6:    result = "6";    break;
        case 7:    result = "7";    break;
        case 8:    result = "8";    break;
        case 9:    result = "9";    break;
    }
    return result;
}