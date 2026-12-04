#include "EventsList.h"

#include <stdio.h>

#include "Date.h"

static const Rectangle eventsListBounds = {660, 190, 600, 700};

void InitEventsList(EventsList *eventsList, LanguageTable* languageTable, Font* font, Event** events, int* numberOfEvents) {
    //  TODO:
    eventsList->languageTable = languageTable;
    eventsList->font = font;
    //  title text
    InitTextField(&eventsList->title, font, "???");
    SetDimensionsForTextField(&eventsList->title.setts, (Vector2){700, 210}, 45.f, TEXT_TOPLEFT);
    //  close button
    Button bttn = eventsList->closeButton.button;
    InitTextFieldButton(&eventsList->closeButton, font, "X", 50.f, (Rectangle){1200, 206, 50, 50}, bttn.normal, bttn.highlighted, bttn.pressed);
    //  add event button
    bttn = eventsList->addEventButton.button;
    InitTextFieldButton(&eventsList->addEventButton, font, "+", 80.f, (Rectangle){700, 790, 50, 50}, bttn.normal, bttn.highlighted, bttn.pressed);
    //  event display buttons
    for (int i = 0; i < MAX_NUMBER_OF_EVENTS_PER_DAY; i++) {
        bttn = eventsList->eventDisplay[i].button;
        InitEventButton(&eventsList->eventDisplay[i], font, 20.f, 35.f, (Rectangle){680, 300 + 55 * i, 500, 50}, bttn.normal, bttn.highlighted, bttn.pressed, nullptr);
        eventsList->eventDisplay[i].beginDate.setts.color = eventsList->textColor;
        eventsList->eventDisplay[i].endDate.setts.color = eventsList->textColor;
        eventsList->eventDisplay[i].eventTitle.setts.color = eventsList->textColor;
    }     //  TODO:   DO IT PLEASE! IT IS SO TOUGH SOMETIMES, YOU KNOW?

    eventsList->active = false;
    eventsList->hidden = true;
    eventsList->wasClosed = false;
    eventsList->titleText[0] = '\0';
}

void DrawEventsList(EventsList *eventsList) {
    if (!eventsList->hidden) {
        DrawRectangle(0, 0, 1920, 1080, eventsList->backgroundColor);
        DrawRectangleLinesEx((Rectangle){eventsListBounds.x - 4.f, eventsListBounds.y - 4.f ,eventsListBounds.width + 8.f, eventsListBounds.height + 8.f}, 4.f, eventsList->windowOutlineColor); //  TODO: make color a variable
        DrawRectangle((int)eventsListBounds.x, (int)eventsListBounds.y ,(int)eventsListBounds.width, (int)eventsListBounds.height, eventsList->windowColor);  //  TODO: make color a variable
        DrawTextField(&eventsList->title);
        DrawTextFieldButton(&eventsList->closeButton);
        DrawTextFieldButton(&eventsList->addEventButton);

        if (eventsList->nrOfEventsForToday != nullptr) {
            for (int i = 0; i < *eventsList->nrOfEventsForToday; i++) {
                DrawEventButton(&eventsList->eventDisplay[i]);
            }
        }
    }
}

void UpdateEventsList(EventsList *eventsList, Vector2 mousePosition) {
    //  TODO:
    if (!eventsList->hidden && eventsList->active) {
        UpdateButton(&eventsList->closeButton.button, mousePosition);
        UpdateButton(&eventsList->addEventButton.button, mousePosition);
        if (WasButtonPressed(&eventsList->closeButton.button)) {
            eventsList->hidden = true;
            eventsList->active = false;
            eventsList->wasClosed = true;
        }
        if (WasButtonPressed(&eventsList->addEventButton.button)) {
            eventsList->active = false;
            //  TODO: there may be a need for an update of the list
        }
        for (int i = 0; i < *eventsList->nrOfEventsForToday && i < MAX_NUMBER_OF_EVENTS_PER_DAY; i++) {
            UpdateEventButton(&eventsList->eventDisplay[i], mousePosition);
        }
    }

}

void UseColorsForEventsList(EventsList *eventsList) {
    eventsList->closeButton.textField.setts.color = eventsList->textColor;
    eventsList->addEventButton.textField.setts.color = eventsList->textColor;
    eventsList->title.setts.color = eventsList->titleTextColor;
    //  TODO:       ##########################################
}

void SetTitleForEventsList(EventsList *eventsList, int year, int month, int day) {
    sprintf(eventsList->titleText, "%d. %s %d", day, GetLanguageUnit(eventsList->languageTable, MonthNumberToString(month))->value, year);
    eventsList->title.text = eventsList->titleText;
}

bool WasClosedEventsList(EventsList *eventsList) {
    bool result = eventsList->wasClosed;
    eventsList->wasClosed = false;
    return result;
}

void RefreshEventsList(EventsList *eventsList) {
    for (int i = 0; i < *eventsList->nrOfEventsForToday && i < MAX_NUMBER_OF_EVENTS_PER_DAY; i++) {
        eventsList->eventDisplay[i].event = &(&eventsList->listOfEventsForToday)[i];
        SetEventInfoForEventButton(&eventsList->eventDisplay[i], eventsList->eventDisplay[i].event);
    }
}