#include "EventEditor.h"

static const Rectangle eventEditorBounds = {660, 190, 600, 700};

void InitEventEditor(EventEditor *eventEditor, LanguageTable* languageTable, Font* font) {
    //  TODO:
    eventEditor->languageTable = languageTable;
    eventEditor->font = font;
    //  close button
    Button bttn = eventEditor->closeButton.button;
    InitTextFieldButton(&eventEditor->closeButton, font, "X", 50.f, (Rectangle){1200, 206, 50, 50}, bttn.normal, bttn.highlighted, bttn.pressed);

    eventEditor->active = false;
    eventEditor->hidden = true;
    eventEditor->wasClosed = false;
}

void DrawEventEditor(EventEditor *eventEditor) {
    if (!eventEditor->hidden) {
        DrawRectangle(0, 0, 1920, 1080, eventEditor->backgroundColor);
        DrawRectangleLinesEx((Rectangle){eventEditorBounds.x - 4.f, eventEditorBounds.y - 4.f ,eventEditorBounds.width + 8.f, eventEditorBounds.height + 8.f}, 4.f, eventEditor->windowOutlineColor); //  TODO: make color a variable
        DrawRectangle((int)eventEditorBounds.x, (int)eventEditorBounds.y ,(int)eventEditorBounds.width, (int)eventEditorBounds.height, eventEditor->windowColor);  //  TODO: make color a variable
        DrawTextFieldButton(&eventEditor->closeButton);
    }
}

void UpdateEventEditor(EventEditor *eventEditor, Vector2 mousePosition) {
    //  TODO:
    if (!eventEditor->hidden && eventEditor->active) {
        UpdateButton(&eventEditor->closeButton.button, mousePosition);
        if (WasButtonPressed(&eventEditor->closeButton.button)) {
            eventEditor->hidden = true;
            eventEditor->active = false;
            eventEditor->wasClosed = true;
        }
    }

}

void UseColorsForEventEditor(EventEditor *eventEditor) {
    eventEditor->closeButton.textField.setts.color = eventEditor->textColor;
    //  TODO:       ##########################################
}

bool WasClosedEventEditor(EventEditor *eventEditor) {
    bool result = eventEditor->wasClosed;
    eventEditor->wasClosed = false;
    return result;
}