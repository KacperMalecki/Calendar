#ifndef CALENDAR_EVENTEDITOR_H
#define CALENDAR_EVENTEDITOR_H

#include "DigitChanger.h"
#include "Event.h"
#include "InputField.h"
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
    bool wasClosed;         //  FLAG
    bool deleteEvent;       //  FLAG
    bool saveEvent;         //  FLAG
    Event** currentEvent;   //  if equals nullptr, it means that a new event is in the making
    //  ui
    TextFieldButton closeButton;
    TextField textDate;
    char dateData[11];
    TextFieldLocalized nameOfTheDay;
    TextFieldLocalized nameSection;
    InputField nameField;
    TextFieldLocalized beginningSection;
    DigitChanger begHourOne;
    DigitChanger begHourTwo;
    DigitChanger begMinOne;
    DigitChanger begMinTwo;
    TextFieldLocalized endSection;
    DigitChanger endHourOne;
    DigitChanger endHourTwo;
    DigitChanger endMinOne;
    DigitChanger endMinTwo;
    TextFieldLocalized notesSection;
    InputField notesField;

    TextFieldLocalizedButton mainButtons[3];
    int activeMainButtons;
}EventEditor;

void InitEventEditor(EventEditor *eventEditor, LanguageTable* languageTable, Font* font, Texture2D* incTxtr, Texture2D* decTxtr);
void DrawEventEditor(EventEditor *eventEditor);
void UpdateEventEditor(EventEditor *eventEditor, Vector2 mousePosition);
void UseColorsForEventEditor(EventEditor *eventEditor);
bool WasClosedEventEditor(EventEditor *eventEditor);
bool IsThereEventToDeleteFromEventEditor(EventEditor *eventEditor);
bool IsThereEventToAddOrSaveFromEventEditor(EventEditor *eventEditor);
void SetDateAndDayNameForEventEditor(EventEditor *eventEditor, int day, int month, int year, char* dayName);
void FillWithEventDataEventEditor(EventEditor *eventEditor, Event** event);
Event RetrieveEventDataFromEventEditor(EventEditor *eventEditor);

#endif //CALENDAR_EVENTEDITOR_H
