#ifndef CALENDAR_EVENTSLIST_H
#define CALENDAR_EVENTSLIST_H
#include "Event.h"
#include "EventButton.h"
#include "LanguageTable.h"
#include "raylib.h"
#include "TextFieldButton.h"
#include "Tile.h"

typedef struct {
    Font* font;
    LanguageTable* languageTable;
    Event* listOfEventsForToday;
    int* nrOfEventsForToday;
    Event** allEvents;
    int* nrOfAllEvents;
    bool hidden;
    bool active;
    Color backgroundColor;
    Color windowColor;
    Color windowOutlineColor;
    Color titleTextColor;
    Color textColor;
    char titleText[64];
    bool wasClosed;
    int dayNr;
    //  ui
    TextField title;
    TextFieldButton closeButton;
    TextFieldButton addEventButton;
    EventButton eventDisplay[MAX_NUMBER_OF_EVENTS_PER_DAY];

}EventsList;

void InitEventsList(EventsList *eventsList, LanguageTable* languageTable, Font* font, Event** events, int* numberOfEvents);
void DrawEventsList(EventsList *eventsList);
void UpdateEventsList(EventsList *eventsList, Vector2 mousePosition);
void UseColorsForEventsList(EventsList *eventsList);
void SetTitleForEventsList(EventsList *eventsList, int year, int month, int day);
bool WasClosedEventsList(EventsList *eventsList);
void RefreshEventsList(EventsList *eventsList);

#endif //CALENDAR_EVENTSLIST_H
