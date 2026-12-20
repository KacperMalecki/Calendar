#include "EventEditor.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

#include "Date.h"
#include "InputField.h"

extern InputField* activeInputField;

static const Rectangle eventEditorBounds = {660, 190, 600, 700};
static void RecalculateButtons(EventEditor* eventEditor);
static bool IsEventDataCorrect(EventEditor* eventEditor);

void InitEventEditor(EventEditor *eventEditor, LanguageTable* languageTable, Font* font, Texture2D* incTxtr, Texture2D* decTxtr) {
    eventEditor->languageTable = languageTable;
    eventEditor->font = font;
    eventEditor->activeMainButtons = 0;
    //  close button
    Button bttn = eventEditor->closeButton.button;
    InitTextFieldButton(&eventEditor->closeButton, font, "X", 50.f, (Rectangle){1200, 206, 50, 50}, bttn.normal, bttn.highlighted, bttn.pressed);
    //  date text
    InitTextField(&eventEditor->textDate, font, eventEditor->dateData);
    SetDimensionsForTextField(&eventEditor->textDate.setts, (Vector2){700, 230}, 45.f, TEXT_LEFT);
    //  name of the day - text
    InitTextFieldLocalized(&eventEditor->nameOfTheDay, font, nullptr);
    SetDimensionsForTextField(&eventEditor->nameOfTheDay.setts, (Vector2){700, 280}, 45.f, TEXT_LEFT);
    //  name section
    InitTextFieldLocalized(&eventEditor->nameSection, font, GetLanguageUnit(languageTable, "Name"));
    SetDimensionsForTextField(&eventEditor->nameSection.setts, (Vector2){700, 375}, 30.f, TEXT_LEFT);
    //  name input field
    bttn = eventEditor->nameField.button;
    InitInputField(&eventEditor->nameField, font, 30.f, 26, (Rectangle){800, 350, 420, 50}, bttn.normal, bttn.highlighted, bttn.pressed);
    //  beginning section
    InitTextFieldLocalized(&eventEditor->beginningSection, font, GetLanguageUnit(languageTable, "Beginning"));
    SetDimensionsForTextField(&eventEditor->beginningSection.setts, (Vector2){700, 485}, 30.f, TEXT_LEFT);
    //  beginning digits changers
    InitDigitChanger(&eventEditor->begHourOne, font, 30.f, (Rectangle){1000, 470, 50, 50}, incTxtr, decTxtr, 0);
    InitDigitChanger(&eventEditor->begHourTwo, font, 30.f, (Rectangle){1040, 470, 50, 50}, incTxtr, decTxtr, 0);
    InitDigitChanger(&eventEditor->begMinOne, font, 30.f, (Rectangle){1150, 470, 50, 50}, incTxtr, decTxtr, 0);
    InitDigitChanger(&eventEditor->begMinTwo, font, 30.f, (Rectangle){1190, 470, 50, 50}, incTxtr, decTxtr, 0);
    //  end section
    InitTextFieldLocalized(&eventEditor->endSection, font, GetLanguageUnit(languageTable, "End"));
    SetDimensionsForTextField(&eventEditor->endSection.setts, (Vector2){700, 615}, 30.f, TEXT_LEFT);
    //  end digits changers
    InitDigitChanger(&eventEditor->endHourOne, font, 30.f, (Rectangle){1000, 600, 50, 50}, incTxtr, decTxtr, 0);
    InitDigitChanger(&eventEditor->endHourTwo, font, 30.f, (Rectangle){1040, 600, 50, 50}, incTxtr, decTxtr, 0);
    InitDigitChanger(&eventEditor->endMinOne, font, 30.f, (Rectangle){1150, 600, 50, 50}, incTxtr, decTxtr, 0);
    InitDigitChanger(&eventEditor->endMinTwo, font, 30.f, (Rectangle){1190, 600, 50, 50}, incTxtr, decTxtr, 0);
    //  notes section
    InitTextFieldLocalized(&eventEditor->notesSection, font, GetLanguageUnit(languageTable, "Notes"));
    SetDimensionsForTextField(&eventEditor->notesSection.setts, (Vector2){700, 700}, 30.f, TEXT_LEFT);
    //  notes input field
    bttn = eventEditor->notesField.button;
    InitInputField(&eventEditor->notesField, font, 30.f, 32, (Rectangle){700, 730, 520, 50}, bttn.normal, bttn.highlighted, bttn.pressed);
    //  main buttons
    for (int i = 0; i < 3; i++) {
        bttn = eventEditor->mainButtons[i].button;
        InitTextFieldLocalizedButton(&eventEditor->mainButtons[i], font, nullptr, 25.f, (Rectangle){700 + 180 * i, 810, 160, 50}, bttn.normal, bttn.highlighted, bttn.pressed);
        InitButton(&eventEditor->mainButtons[i].button, (Rectangle){700 + 180 * i, 810, 160, 50}, bttn.normal, bttn.highlighted, bttn.pressed);
        SetDimensionsForTextField(&eventEditor->mainButtons[i].textFieldLocalized.setts, (Vector2){780 + 180 * i, 835}, 25.f, TEXT_CENTER);
    }

    eventEditor->active = false;
    eventEditor->hidden = true;
    eventEditor->wasClosed = false;
    eventEditor->deleteEvent = false;
    eventEditor->saveEvent = false;
}

void DrawEventEditor(EventEditor *eventEditor) {
    if (!eventEditor->hidden) {
        DrawRectangle(0, 0, 1920, 1080, eventEditor->backgroundColor);
        DrawRectangleLinesEx((Rectangle){eventEditorBounds.x - 4.f, eventEditorBounds.y - 4.f ,eventEditorBounds.width + 8.f, eventEditorBounds.height + 8.f}, 4.f, eventEditor->windowOutlineColor); //  TODO: make color a variable
        DrawRectangle((int)eventEditorBounds.x, (int)eventEditorBounds.y ,(int)eventEditorBounds.width, (int)eventEditorBounds.height, eventEditor->windowColor);  //  TODO: make color a variable
        DrawTextFieldButton(&eventEditor->closeButton);
        DrawTextField(&eventEditor->textDate);
        DrawTextFieldLocalized(&eventEditor->nameOfTheDay);
        DrawTextFieldLocalized(&eventEditor->nameSection);
        DrawInputField(&eventEditor->nameField);
        DrawTextFieldLocalized(&eventEditor->beginningSection);
        DrawDigitChanger(&eventEditor->begHourOne);
        DrawDigitChanger(&eventEditor->begHourTwo);
        DrawDigitChanger(&eventEditor->begMinOne);
        DrawDigitChanger(&eventEditor->begMinTwo);
        DrawTextFieldLocalized(&eventEditor->endSection);
        DrawDigitChanger(&eventEditor->endHourOne);
        DrawDigitChanger(&eventEditor->endHourTwo);
        DrawDigitChanger(&eventEditor->endMinOne);
        DrawDigitChanger(&eventEditor->endMinTwo);
        DrawTextFieldLocalized(&eventEditor->notesSection);
        DrawInputField(&eventEditor->notesField);
        //  main buttons
        for (int i = 0; i < eventEditor->activeMainButtons; i++) {
            DrawTextFieldLocalizedButton(&eventEditor->mainButtons[i]);
        }
    }
}

void UpdateEventEditor(EventEditor *eventEditor, Vector2 mousePosition) {
    if (!eventEditor->hidden && eventEditor->active) {
        //  reset selected input field on mouse click
        if (IsMouseButtonReleased(0)) {
            activeInputField = nullptr;
        }

        //  close button
        UpdateButton(&eventEditor->closeButton.button, mousePosition);
        if (WasButtonPressed(&eventEditor->closeButton.button)) {
            eventEditor->hidden = true;
            eventEditor->active = false;
            eventEditor->wasClosed = true;
        }
        //  name input field
        UpdateInputField(&eventEditor->nameField, mousePosition);
        //  notes input field
        UpdateInputField(&eventEditor->notesField, mousePosition);
        //  beginning digit changers
        UpdateDigitChanger(&eventEditor->begHourOne, mousePosition);
        UpdateDigitChanger(&eventEditor->begHourTwo, mousePosition);
        UpdateDigitChanger(&eventEditor->begMinOne, mousePosition);
        UpdateDigitChanger(&eventEditor->begMinTwo, mousePosition);
        //  end digit changers
        UpdateDigitChanger(&eventEditor->endHourOne, mousePosition);
        UpdateDigitChanger(&eventEditor->endHourTwo, mousePosition);
        UpdateDigitChanger(&eventEditor->endMinOne, mousePosition);
        UpdateDigitChanger(&eventEditor->endMinTwo, mousePosition);

        //
       if (HasIDigitChangerChangeValue(&eventEditor->begHourOne) || HasIDigitChangerChangeValue(&eventEditor->begHourTwo) ||
            HasIDigitChangerChangeValue(&eventEditor->begMinOne) || HasIDigitChangerChangeValue(&eventEditor->begMinTwo) ||
            HasIDigitChangerChangeValue(&eventEditor->endHourOne) || HasIDigitChangerChangeValue(&eventEditor->endHourTwo) ||
            HasIDigitChangerChangeValue(&eventEditor->endMinOne) || HasIDigitChangerChangeValue(&eventEditor->endMinTwo) ||
        activeInputField == &eventEditor->nameField || activeInputField == &eventEditor->notesField) {
           RecalculateButtons(eventEditor);
       }

        //  main buttons
        for (int i = 0; i < eventEditor->activeMainButtons; i++) {
            UpdateButton(&eventEditor->mainButtons[i].button, mousePosition);
        }
        //  cancel button
        if (WasButtonPressed(&eventEditor->mainButtons[0].button)) {
            eventEditor->hidden = true;
            eventEditor->active = false;
            eventEditor->wasClosed = true;
        }
        //  delete button
        if (eventEditor->currentEvent != nullptr && WasButtonPressed(&eventEditor->mainButtons[1].button)) {
            eventEditor->hidden = true;
            eventEditor->active = false;
            eventEditor->wasClosed = true;
            eventEditor->deleteEvent = true;
        }
        //  add event
        if (eventEditor->currentEvent == nullptr && eventEditor->activeMainButtons > 1 && WasButtonPressed(&eventEditor->mainButtons[1].button)) {
            eventEditor->hidden = true;
            eventEditor->active = false;
            eventEditor->wasClosed = true;
            eventEditor->saveEvent = true;
        }
        //  save event
        if (eventEditor->currentEvent != nullptr && eventEditor->activeMainButtons > 2 && WasButtonPressed(&eventEditor->mainButtons[2].button)) {
            eventEditor->hidden = true;
            eventEditor->active = false;
            eventEditor->wasClosed = true;
            eventEditor->saveEvent = true;
        }
    }

}

void UseColorsForEventEditor(EventEditor *eventEditor) {
    eventEditor->closeButton.textField.setts.color = eventEditor->textColor;
    eventEditor->textDate.setts.color = eventEditor->textColor;
    eventEditor->nameOfTheDay.setts.color = eventEditor->textColor;
    eventEditor->nameSection.setts.color = eventEditor->textColor;
    eventEditor->nameField.display.setts.color = eventEditor->textColor;
    eventEditor->beginningSection.setts.color = eventEditor->textColor;
    eventEditor->begHourOne.digitDisplay.setts.color = eventEditor->textColor;
    eventEditor->begHourTwo.digitDisplay.setts.color = eventEditor->textColor;
    eventEditor->begMinOne.digitDisplay.setts.color = eventEditor->textColor;
    eventEditor->begMinTwo.digitDisplay.setts.color = eventEditor->textColor;
    eventEditor->endSection.setts.color = eventEditor->textColor;
    eventEditor->endHourOne.digitDisplay.setts.color = eventEditor->textColor;
    eventEditor->endHourTwo.digitDisplay.setts.color = eventEditor->textColor;
    eventEditor->endMinOne.digitDisplay.setts.color = eventEditor->textColor;
    eventEditor->endMinTwo.digitDisplay.setts.color = eventEditor->textColor;
    eventEditor->notesSection.setts.color = eventEditor->textColor;
    eventEditor->notesField.display.setts.color = eventEditor->textColor;
    for (int i = 0; i < 3; i++) {
        eventEditor->mainButtons[i].textFieldLocalized.setts.color = eventEditor->textColor;
    }
    //  TODO:       ##########################################
}

bool WasClosedEventEditor(EventEditor *eventEditor) {
    bool result = eventEditor->wasClosed;
    eventEditor->wasClosed = false;
    return result;
}

bool IsThereEventToDeleteFromEventEditor(EventEditor *eventEditor) {
    bool result = eventEditor->deleteEvent;
    eventEditor->deleteEvent = false;
    return result;
}
bool IsThereEventToAddOrSaveFromEventEditor(EventEditor *eventEditor) {
    bool result = eventEditor->saveEvent;
    eventEditor->saveEvent = false;
    return result;
}

void SetDateAndDayNameForEventEditor(EventEditor *eventEditor, int day, int month, int year, char* dayName) {
    eventEditor->dateData[0] = '0' + day / 10;
    eventEditor->dateData[1] = '0' + day % 10;
    eventEditor->dateData[2] = eventEditor->dateData[5] = '.';
    eventEditor->dateData[3] = '0' + month / 10;
    eventEditor->dateData[4] = '0' + month % 10;
    eventEditor->dateData[6] = '0' + year / 1000;
    eventEditor->dateData[7] = '0' + year / 100 % 10;
    eventEditor->dateData[8] = '0' + year / 10 % 10;
    eventEditor->dateData[9] = '0' + year % 10;
    eventEditor->dateData[10] = '\0';

    eventEditor->nameOfTheDay.localizedText = GetLanguageUnit(eventEditor->languageTable, dayName);
}

void FillWithEventDataEventEditor(EventEditor *eventEditor, Event** event) {
    eventEditor->currentEvent = event;
    if (event == nullptr) {
        InputFieldSetText(&eventEditor->nameField, GetLanguageUnit(eventEditor->languageTable, "NewEvent")->value);
        SetValueForDigitChanger(&eventEditor->begHourOne, 0);
        SetValueForDigitChanger(&eventEditor->begHourTwo, 0);
        SetValueForDigitChanger(&eventEditor->begMinOne, 0);
        SetValueForDigitChanger(&eventEditor->begMinTwo, 0);

        SetValueForDigitChanger(&eventEditor->endHourOne, 0);
        SetValueForDigitChanger(&eventEditor->endHourTwo, 0);
        SetValueForDigitChanger(&eventEditor->endMinOne, 0);
        SetValueForDigitChanger(&eventEditor->endMinTwo, 0);

        InputFieldSetText(&eventEditor->notesField, "[...]");

        eventEditor->mainButtons[0].textFieldLocalized.localizedText = GetLanguageUnit(eventEditor->languageTable, "Cancel");
        eventEditor->mainButtons[1].textFieldLocalized.localizedText = GetLanguageUnit(eventEditor->languageTable, "Add");

    }
    else {
        InputFieldSetText(&eventEditor->nameField, (**event).name);
        SetValueForDigitChanger(&eventEditor->begHourOne, (**event).beginHour / 10);
        SetValueForDigitChanger(&eventEditor->begHourTwo, (**event).beginHour % 10);
        SetValueForDigitChanger(&eventEditor->begMinOne, (**event).beginMinute / 10);
        SetValueForDigitChanger(&eventEditor->begMinTwo, (**event).beginMinute % 10);

        SetValueForDigitChanger(&eventEditor->endHourOne, (**event).endHour / 10);
        SetValueForDigitChanger(&eventEditor->endHourTwo, (**event).endHour % 10);
        SetValueForDigitChanger(&eventEditor->endMinOne, (**event).endMinute / 10);
        SetValueForDigitChanger(&eventEditor->endMinTwo, (**event).endMinute % 10);

        InputFieldSetText(&eventEditor->notesField, (**event).description);

        eventEditor->mainButtons[0].textFieldLocalized.localizedText = GetLanguageUnit(eventEditor->languageTable, "Cancel");
        eventEditor->mainButtons[1].textFieldLocalized.localizedText = GetLanguageUnit(eventEditor->languageTable, "Delete");
        eventEditor->mainButtons[2].textFieldLocalized.localizedText = GetLanguageUnit(eventEditor->languageTable, "Save");
    }

    RecalculateButtons(eventEditor);
}

Event RetrieveEventDataFromEventEditor(EventEditor *eventEditor) {
    Event event = {};
    char buffer;
    sscanf(eventEditor->dateData, "%d%c%d%c%d", &event.beginDay, &buffer, &event.beginMonth, &buffer, &event.beginYear);
    event.endYear = event.beginYear;
    event.endMonth = event.beginMonth;
    event.endDay = event.beginDay;

    event.beginHour = eventEditor->begHourOne.value * 10 + eventEditor->begHourTwo.value;
    event.beginMinute = eventEditor->begMinOne.value * 10 + eventEditor->begMinTwo.value;
    event.endHour = eventEditor->endHourOne.value * 10 + eventEditor->endHourTwo.value;
    event.endMinute = eventEditor->endMinOne.value * 10 + eventEditor->endMinTwo.value;

    event.name = eventEditor->nameField.text;
    event.textLinesOfDescription = 1;
    event.description = eventEditor->notesField.text;
    return event;
}

static void RecalculateButtons(EventEditor* eventEditor) {
    if (eventEditor->currentEvent == nullptr) {
        eventEditor->activeMainButtons = (IsEventDataCorrect(eventEditor))? 2 : 1;
    }
    else {
        eventEditor->activeMainButtons = (IsEventDataCorrect(eventEditor))? 3 : 2;
    }
}

static bool IsEventDataCorrect(EventEditor* eventEditor) {
    bool result = false;
    int begHour = eventEditor->begHourOne.value * 10 + eventEditor->begHourTwo.value,
        begMin = eventEditor->begMinOne.value * 10 + eventEditor->begMinTwo.value,
        endHour = eventEditor->endHourOne.value * 10 + eventEditor->endHourTwo.value,
        endMin = eventEditor->endMinOne.value * 10 + eventEditor->endMinTwo.value;
    if (begHour <= 23 && begMin <= 59 && endHour <= 23 && endMin <= 59 &&
        begHour <= endHour && ((begHour == endHour && begMin < endMin) || begHour != endHour) &&
        strlen(eventEditor->nameField.text) > 0 && strlen(eventEditor->notesField.text) > 0) {
        result = true;
    }
    return result;
}