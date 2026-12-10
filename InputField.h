#ifndef CALENDAR_INPUTFIELD_H
#define CALENDAR_INPUTFIELD_H
#include "Button.h"
#include "TextField.h"

#define INPUT_FIELD_LIMIT 64

typedef struct {
    Button button;
    char text[INPUT_FIELD_LIMIT];
    TextField display;
    Rectangle posSize;
    int index;
    float glyphWidth;
    int textMaxLength;
}InputField;

void InitInputField(InputField* inputField, Font* font, float fontSize, int textMaxLength, Rectangle posSize, Color normal, Color highlighted, Color pressed);
void DrawInputField(InputField* inputField);
void UpdateInputField(InputField* inputField, Vector2 mousePos);
void InputFieldSetMaxLength(InputField* inputField, int textMaxLength);
void InputFieldSetText(InputField* inputField, char* text);

#endif //CALENDAR_INPUTFIELD_H
