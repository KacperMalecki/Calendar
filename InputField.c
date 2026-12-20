#include "InputField.h"

#include <stdio.h>
#include <string.h>

InputField* activeInputField = nullptr;

static void WriteCharacter(InputField* inputField, int character);
static void RemoveCharacter(InputField* inputField, bool removeFromTheRightSide);
static void UpdateIndexPosition(InputField* inputField);

void InitInputField(InputField* inputField, Font* font, float fontSize, int textMaxLength, Rectangle posSize, Color normal, Color highlighted, Color pressed) {
    InitTextField(&inputField->display, font, inputField->text);
    SetDimensionsForTextField(&inputField->display.setts, (Vector2){posSize.x, posSize.y + posSize.height / 2}, fontSize, TEXT_LEFT);
    inputField->posSize = posSize;
    InitButton(&(inputField->button), posSize, normal, highlighted, pressed);

    inputField->index = 0;
    inputField->glyphWidth = .0f;
    InputFieldSetMaxLength(inputField, textMaxLength);
    InputFieldSetText(inputField, inputField->text);
    //  TODO: test
    InputFieldSetText(inputField,"Hallo :)");
    /*WriteCharacter(inputField, -59);
    WriteCharacter(inputField, -70);
    printf("char: %d %d", inputField->text[1], inputField->text[2]);
    fflush(stdout);*/
}

void DrawInputField(InputField* inputField) {
    DrawRectangle(inputField->posSize.x, inputField->posSize.y, inputField->posSize.width, inputField->posSize.height, inputField->button.currentClr);
    DrawTextField(&inputField->display);
    if (activeInputField == inputField) {
        DrawRectangle(inputField->posSize.x + inputField->glyphWidth * (float)inputField->index, inputField->posSize.y + (inputField->posSize.height - 45) / 2, 1, 45, inputField->display.setts.color);
    }
}

void UpdateInputField(InputField* inputField, Vector2 mousePos) {
    UpdateButton(&inputField->button, mousePos);
    if (WasButtonPressed(&inputField->button)) {
        activeInputField = inputField;
    }

    if (activeInputField == inputField) {
        //  INDEX CONTROL
        if (IsKeyPressed(KEY_LEFT)) {
            if (inputField->index > 0) {
                inputField->index--;
            }
        }
        else if (IsKeyPressed(KEY_RIGHT)) {
            if (inputField->index < strlen(inputField->text)) {
                inputField->index++;
            }
        }
        else if (IsKeyPressed(KEY_BACKSPACE)) {
            RemoveCharacter(inputField, false);
        }
        else if (IsKeyPressed(KEY_DELETE)) {
            RemoveCharacter(inputField, true);
        }
        //  INPUT CONTROL
        else {
            bool smallSize = true, alterKey = false;
            int keyValue = 0;
            //  modifiers
            if (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)) {
                smallSize = false;
            }
            if (IsKeyDown(KEY_RIGHT_ALT)) {
                alterKey = true;
            }
            //  character value
            keyValue = GetKeyPressed();
            if (!(keyValue >= ' ' && keyValue <= '~')) {
                keyValue = 0;
            }

            if (keyValue != 0) {
                if (keyValue >= 'A' && keyValue <= 'Z') {
                    if (alterKey) {
                        switch (keyValue) {
                            case KEY_A:
                                keyValue = 177;
                        }
                    }
                    else {
                        if (smallSize) {
                            keyValue += 32;
                        }
                    }
                }
                else if (keyValue >= '0' && keyValue <= '9' && !smallSize) {
                    switch (keyValue) {
                        case '0':   keyValue = ')'; break;
                        case '1':   keyValue = '!'; break;
                        case '2':   keyValue = '@'; break;
                        case '3':   keyValue = '#'; break;
                        case '4':   keyValue = '$'; break;
                        case '5':   keyValue = '%'; break;
                        case '6':   keyValue = '^'; break;
                        case '7':   keyValue = '&'; break;
                        case '8':   keyValue = '*'; break;
                        case '9':   keyValue = '('; break;
                    }
                }
                else if (!smallSize) {
                    switch (keyValue) {
                        case '-':   keyValue = '_'; break;
                        case '=':   keyValue = '+'; break;
                        case '[':   keyValue = '{'; break;
                        case ']':   keyValue = '}'; break;
                        case '\\':   keyValue = '|'; break;
                        case ';':   keyValue = ':'; break;
                        case '\'':   keyValue = '"'; break;
                        case ',':   keyValue = '<'; break;
                        case '.':   keyValue = '>'; break;
                        case '/':   keyValue = '?'; break;
                    }
                }
                WriteCharacter(inputField, keyValue);
            }
        }
    }
}

void InputFieldSetMaxLength(InputField* inputField, int textMaxLength) {
    inputField->textMaxLength = textMaxLength;
    if (textMaxLength <= 0) {
        inputField->textMaxLength = 0;
    }
    else if (textMaxLength >= INPUT_FIELD_LIMIT - 1) {
        inputField->textMaxLength = INPUT_FIELD_LIMIT - 1;
    }
    inputField->text[inputField->textMaxLength] = '\0';
}

void InputFieldSetText(InputField* inputField, char* text) {
    strcpy(inputField->text, text);
    inputField->index = (int)strlen(inputField->text);
    UpdateIndexPosition(inputField);
}

static void WriteCharacter(InputField* inputField, int character) {
    if (strlen(inputField->text) + 1 <= inputField->textMaxLength) {
        inputField->text[(int)(strlen(inputField->text)) + 1] = '\0';
        for (int i = (int)(strlen(inputField->text)); i >= inputField->index + 1; i--) {
            inputField->text[i] = inputField->text[i - 1];
        }
        inputField->text[inputField->index++] = character;
        UpdateIndexPosition(inputField);
    }
}

static void RemoveCharacter(InputField* inputField, bool removeFromTheRightSide) {
    int newLength = (int)(strlen(inputField->text)) - 1;
    if (!removeFromTheRightSide && (inputField->index > 0)) {
        inputField->index--;
        for (int i = inputField->index; i < newLength; i++) {
            inputField->text[i] = inputField->text[i + 1];
        }
        inputField->text[newLength] = '\0';
        UpdateIndexPosition(inputField);
    }
    else if (removeFromTheRightSide && (inputField->index < (int)(strlen(inputField->text)))) {
        for (int i = inputField->index; i < newLength; i++) {
            inputField->text[i] = inputField->text[i + 1];
        }
        inputField->text[newLength] = '\0';
        UpdateIndexPosition(inputField);
    }
}

static void UpdateIndexPosition(InputField* inputField) {
    if (strlen(inputField->text) == 0) {
        inputField->glyphWidth = 0;
    }
    else {
        inputField->glyphWidth = MeasureTextEx(*inputField->display.setts.font, inputField->display.text, inputField->display.setts.size, inputField->display.setts.spacing).x / (float)strlen(inputField->display.text);
    }
}