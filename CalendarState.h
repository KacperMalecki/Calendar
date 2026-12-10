#ifndef CALENDAR_CALENDARSTATE_H
#define CALENDAR_CALENDARSTATE_H

#include "Calendar.h"
#include "ColorTheme.h"
#include "EventEditor.h"
#include "EventsList.h"
#include "MonthSelector.h"
#include "ProgramState.h"
#include "Settings.h"
#include "TextureButton.h"
#include "TodayDisplay.h"

typedef struct{
    //  external data
    LanguageTable* languageTable;
    Settings* settings;
    Event** events;
    int *nrOfEvents;
    ColorTheme* colorTheme;
    Font* font;
    char* errorMessageDest;
    Texture2D settingsTxtr;
    Texture2D previousMonthTxtr;
    Texture2D nextMonthTxtr;
    Texture2D decreaseTxtr;
    Texture2D increaseTxtr;
    //  ui data
    Color backgroundColor;
    Calendar calendar;
    TextureButton settingsButton;
    TodayDisplay todayDisplay;
    MonthSelector monthSelector;
    EventsList eventsListWindow;
    EventEditor eventEditor;
}CalendarState;

void InitCalendarState(CalendarState* calendarState, LanguageTable* languageTable, Settings* settings, Event** events, int* nrOfEvents, ColorTheme* colorTheme, Font* font, char* errorMessage);
void RunCalendarState(CalendarState* calendarState, ProgramState* currentProgramState);
void UnloadCalendarState(CalendarState* calendarState);

#endif //CALENDAR_CALENDARSTATE_H
