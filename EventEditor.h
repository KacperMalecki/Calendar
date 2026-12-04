#ifndef CALENDAR_EVENTEDITOR_H
#define CALENDAR_EVENTEDITOR_H

#include "Event.h"
#include "LanguageTable.h"
#include "raylib.h"
#include "TextFieldButton.h"

typedef struct {
    Font* font;
    LanguageTable* languageTable;
    Event** allEvents;
    int* nrOfAllEvents;
    bool hidden;
    bool active;
    Color backgroundColor;
    Color windowColor;
    Color windowOutlineColor;
    Color textColor;
    bool wasClosed;
    Event** currentEvent;   //  if equals nullptr, it means that a new event is in the making
    //  ui
    TextFieldButton closeButton;
    TextField textDate;
    TextFieldLocalized textDTW;
    TextFieldLocalized textBeginning;
    TextFieldLocalized textEnding;
    TextFieldLocalized textName;
}EventEditor;

void InitEventEditor(EventEditor *eventEditor, LanguageTable* languageTable, Font* font);
void DrawEventEditor(EventEditor *eventEditor);
void UpdateEventEditor(EventEditor *eventEditor, Vector2 mousePosition);
void UseColorsForEventEditor(EventEditor *eventEditor);
bool WasClosedEventEditor(EventEditor *eventEditor);

#endif //CALENDAR_EVENTEDITOR_H
