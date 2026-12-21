#include "CalendarState.h"
#include <stdlib.h>
#include <string.h>

#include "Date.h"

extern const char* DARK_THEME_PATH;
extern const char* SETTINGS_TEXTURE_PATH;
extern const char* LEFT_ARROW_TEXTURE_PATH;
extern const char* RIGHT_ARROW_TEXTURE_PATH;
extern const char* UP_ARROW_TEXTURE_PATH;
extern const char* DOWN_ARROW_TEXTURE_PATH;

static void Update(CalendarState* calendarState, ProgramState* currentProgramState);
static void Draw(CalendarState *calendarState);
void OpenSettings(ProgramState* currentProgramState);
static void UseColorTheme(CalendarState* calendarState, ColorTheme* colorTheme);
static void TryToDeleteEvent(CalendarState* calendarState);
static void TryToAddSaveEvent(CalendarState* calendarState);

void InitCalendarState(CalendarState* calendarState, LanguageTable* languageTable, Settings* settings, Event** events, int* nrOfEvents, ColorTheme* colorTheme, Font* font, char* errorMessage) {
    //  Load texture
    calendarState->settingsTxtr = LoadTexture(SETTINGS_TEXTURE_PATH);      //  TODO: error check
    calendarState->previousMonthTxtr = LoadTexture(LEFT_ARROW_TEXTURE_PATH);
    calendarState->nextMonthTxtr = LoadTexture(RIGHT_ARROW_TEXTURE_PATH);
    calendarState->increaseTxtr = LoadTexture(UP_ARROW_TEXTURE_PATH);
    calendarState->decreaseTxtr = LoadTexture(DOWN_ARROW_TEXTURE_PATH);
    //  Calendar initialization
    calendarState->calendar = (Calendar){{90.f, 200.f}, {240.f, 135.f}, {8.f, 8.f}};
    calendarState->calendar.textOffsetForWeekNumbers = (Vector2){10,10};
    calendarState->calendar.fontSize = 50.f;
    calendarState->calendar.fdw = settings->fdw;

    calendarState->languageTable = languageTable;
    calendarState->settings = settings;
    calendarState->events = events;
    calendarState->nrOfEvents = nrOfEvents;
    calendarState->colorTheme = colorTheme;
    calendarState->font = font;
    calendarState->errorMessageDest = errorMessage;
    UseColorTheme(calendarState, colorTheme);

    InitCalendar(&calendarState->calendar, calendarState->languageTable, calendarState->font, calendarState->events, calendarState->nrOfEvents);
    //  Settings button
    Button* bttn = &calendarState->settingsButton.button;
    InitTextureButton(&calendarState->settingsButton, (Vector2){1846, 10}, bttn->normal, bttn->highlighted, bttn->pressed, &calendarState->settingsTxtr);
    //  today display
    InitTodayDisplay(&calendarState->todayDisplay, calendarState->languageTable, font, (Vector2){1360, 60});
    //  month selector
    bttn = &calendarState->monthSelector.previousMonth.button;
    InitMonthSelector(&calendarState->monthSelector, &calendarState->calendar, font, languageTable, bttn->normal, bttn->highlighted, bttn->pressed, &calendarState->previousMonthTxtr, &calendarState->nextMonthTxtr);
    SetPositionForMonthSelector(&calendarState->monthSelector, (Vector2){90.f, 85.f});
    //  Events List Window
    InitEventsList(&calendarState->eventsListWindow, languageTable, font, events, calendarState->nrOfEvents);
    //  Event Editor Window
    InitEventEditor(&calendarState->eventEditor, languageTable, font, &calendarState->increaseTxtr, &calendarState->decreaseTxtr);
}

void RunCalendarState(CalendarState* calendarState, ProgramState* currentProgramState) {
    while (*currentProgramState == STATE_CALENDAR && !WindowShouldClose()) {
        // Update
        Update(calendarState, currentProgramState);

        // Draw
        OnBeginDrawing();

        Draw(calendarState);

        OnEndDrawing();
    }

    if (WindowShouldClose() && *currentProgramState != STATE_FATAL_ERROR) {
        *currentProgramState = STATE_CLOSE_THE_PROGRAM;
    }
}

void UnloadCalendarState(CalendarState* calendarState) {
    UnloadTexture(calendarState->settingsTxtr);
    UnloadTexture(calendarState->previousMonthTxtr);
    UnloadTexture(calendarState->nextMonthTxtr);
    UnloadTexture(calendarState->increaseTxtr);
    UnloadTexture(calendarState->decreaseTxtr);
}

static void Update(CalendarState* calendarState, ProgramState* currentProgramState) {
    //  scaling mouse position
    Vector2 mousePosScaled;
    ScaleMousePosition(&mousePosScaled);

    //  UPDATE
    //  Fullscreen hotkey
    if (IsKeyReleased(KEY_F1)) {
        ToggleFullscreen();
        if (!IsWindowFullscreen()) {
            MaximizeWindow();
        }
    }
    //  check potential changes to events list
    TryToDeleteEvent(calendarState);
    TryToAddSaveEvent(calendarState);

    //  activate Event List
    if (WasClosedEventsList(&calendarState->eventsListWindow)) {
        calendarState->eventsListWindow.active = false;
        calendarState->eventsListWindow.hidden = true;
    }
    //  deactivate Event Editor
    if (WasClosedEventEditor(&calendarState->eventEditor)) {
        calendarState->eventEditor.active = false;
        calendarState->eventEditor.hidden = true;
        calendarState->eventsListWindow.active = true;
        calendarState->eventsListWindow.hidden = false;
    }
    //  activate Event Editor
    if (!calendarState->eventsListWindow.hidden && !calendarState->eventsListWindow.active) {
        calendarState->eventEditor.active = true;
        calendarState->eventEditor.hidden = false;
    }

    //  on event editor active
    if (calendarState->eventEditor.active) {
        UpdateEventEditor(&calendarState->eventEditor, mousePosScaled);
    }
    //  on events list active
    else if (calendarState->eventsListWindow.active) {
        UpdateEventsList(&calendarState->eventsListWindow, mousePosScaled);
        for (int i = 0; i < *calendarState->eventsListWindow.nrOfEventsForToday; i++) {
            if (WasButtonPressed(&calendarState->eventsListWindow.eventDisplay[i].button)) {
                calendarState->eventsListWindow.active = false;
                FillWithEventDataEventEditor(&calendarState->eventEditor, &calendarState->eventsListWindow.eventDisplay[i].event);
            }
        }
        if (WasButtonPressed(&calendarState->eventsListWindow.addEventButton.button)) {
            calendarState->eventsListWindow.active = false;
            FillWithEventDataEventEditor(&calendarState->eventEditor, nullptr);
        }
    }
    //  no windows present
    else if (calendarState->eventsListWindow.hidden && !calendarState->eventsListWindow.active && calendarState->eventEditor.hidden && !calendarState->eventEditor.active) {
        //  Calendar
        UpdateCalendar(&calendarState->calendar, mousePosScaled);
        for (int i = 0; i < 6; i++) {
            for (int j = 0; j < 7; j++) {
                if (WasButtonPressed(&calendarState->calendar.tiles[i][j].button) && !CompareColors(&calendarState->calendar.tiles[i][j].button.normal, &calendarState->calendar.tiles[i][j].button.pressed)) {
                    calendarState->eventsListWindow.active = true;
                    calendarState->eventsListWindow.hidden = false;
                    SetTitleForEventsList(&calendarState->eventsListWindow, calendarState->calendar.tiles[i][j].year, calendarState->calendar.tiles[i][j].month, calendarState->calendar.tiles[i][j].day);
                    calendarState->eventsListWindow.nrOfEventsForToday = &calendarState->calendar.tiles[i][j].nrOfEvents;
                    calendarState->eventsListWindow.listOfEventsForToday = *(calendarState->calendar.tiles[i][j].events);
                    RefreshEventsList(&calendarState->eventsListWindow);
                    //  event editor preparation
                    time_t t = time(nullptr);
                    struct tm *localTime = localtime(&t);
                    localTime->tm_year = calendarState->calendar.tiles[i][j].year - 1900;
                    localTime->tm_mon = calendarState->calendar.tiles[i][j].month - 1;
                    localTime->tm_mday = calendarState->calendar.tiles[i][j].day;
                    mktime(localTime);
                    int wday = localTime->tm_wday == 0 ? 7: localTime->tm_wday;
                    SetDateAndDayNameForEventEditor(&calendarState->eventEditor, calendarState->calendar.tiles[i][j].day, calendarState->calendar.tiles[i][j].month, calendarState->calendar.tiles[i][j].year, DayOfTheWeekToString(wday));
                }
            }
        }
        //  settings button
        UpdateButton(&calendarState->settingsButton.button, mousePosScaled);
        if (WasButtonPressed(&calendarState->settingsButton.button)) {
            *currentProgramState = STATE_SETTINGS;
        }
        //  Month selector
        UpdateMonthSelector(&calendarState->monthSelector, mousePosScaled);
    }
};

static void Draw(CalendarState *calendarState) {
    ClearBackground(calendarState->backgroundColor);
    DrawCalendar(&calendarState->calendar, calendarState->font);
    DrawTextureButton(&calendarState->settingsButton);
    DrawTodayDisplay(&calendarState->todayDisplay);
    DrawMonthSelector(&calendarState->monthSelector);
    //  draw Events List Window if not hidden
    if (!calendarState->eventsListWindow.hidden) {
        DrawEventsList(&calendarState->eventsListWindow);
    }
    //  draw Event Editor if not hidden
    if (!calendarState->eventEditor.hidden) {
        DrawEventEditor(&calendarState->eventEditor);
    }
}

void OpenSettings(ProgramState* currentProgramState) {
    *currentProgramState = STATE_SETTINGS;
}

static void UseColorTheme(CalendarState* calendarState, ColorTheme* colorTheme) {
    //  calendar - colors
    ButtonTheme* bttnTheme = GetButtonTheme(colorTheme, "CalendarNormalTile");
    SingleTheme* snglTheme = GetSingleTheme(colorTheme, "CalendarOutNormalTile");
    calendarState->calendar.normalDayClr = bttnTheme->normal;
    calendarState->calendar.highlightedDayClr = bttnTheme->highlight;
    calendarState->calendar.pressedDayClr = bttnTheme->pressed;
    calendarState->calendar.normalOutDayClr = snglTheme->clr;
    bttnTheme = GetButtonTheme(colorTheme, "CalendarWeekendTile");
    snglTheme = GetSingleTheme(colorTheme, "CalendarOutWeekendTile");
    calendarState->calendar.weekendDayClr = bttnTheme->normal;
    calendarState->calendar.weekendHighlightedDayClr = bttnTheme->highlight;
    calendarState->calendar.weekendPressedDayClr = bttnTheme->pressed;
    calendarState->calendar.weekendOutDayClr = snglTheme->clr;
    calendarState->calendar.eventClr = GetSingleTheme(colorTheme, "EventIndicator")->clr;
    SetTextColorsForCalendar(&calendarState->calendar, GetSingleTheme(colorTheme, "TitleText")->clr, GetSingleTheme(colorTheme, "DefaultButtonText")->clr);
    //  settings button - colors
    bttnTheme = GetButtonTheme(colorTheme, "SettingsButton");
    SetColorsForButton(&calendarState->settingsButton.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    //  background color
    snglTheme = GetSingleTheme(colorTheme, "BackgroundCal");
    calendarState->backgroundColor = snglTheme->clr;
    //  today display - colors
    snglTheme = GetSingleTheme(colorTheme, "TitleText");
    calendarState->todayDisplay.yearText.setts.color = snglTheme->clr;
    calendarState->todayDisplay.monthText.setts.color = snglTheme->clr;
    calendarState->todayDisplay.dayText.setts.color = snglTheme->clr;
    calendarState->todayDisplay.dayOfTheWeekText.setts.color = snglTheme->clr;
    //  month selector - colors
    snglTheme = GetSingleTheme(colorTheme, "TitleText");
    calendarState->monthSelector.yearDisplay.setts.color = snglTheme->clr;
    calendarState->monthSelector.monthDisplay.setts.color = snglTheme->clr;
    SetColorsForButton(&calendarState->monthSelector.previousMonth.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->monthSelector.nextMonth.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    //  events list - colors
    calendarState->eventsListWindow.backgroundColor = GetSingleTheme(colorTheme, "ForegroundForWindow")->clr;
    calendarState->eventsListWindow.windowColor = GetSingleTheme(colorTheme, "WindowColor")->clr;
    calendarState->eventsListWindow.windowOutlineColor = GetSingleTheme(colorTheme, "WindowOutlineColor")->clr;
    calendarState->eventsListWindow.titleTextColor = GetSingleTheme(colorTheme, "WindowTitleText")->clr;
    calendarState->eventsListWindow.textColor = GetSingleTheme(colorTheme, "WindowNormalText")->clr;
    bttnTheme = GetButtonTheme(colorTheme, "WindowSmallButton");
    SetColorsForButton(&calendarState->eventsListWindow.closeButton.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->eventsListWindow.addEventButton.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    bttnTheme = GetButtonTheme(colorTheme, "WindowEventButton");
    for (int i = 0; i < MAX_NUMBER_OF_EVENTS_PER_DAY; i++) {
        SetColorsForButton(&calendarState->eventsListWindow.eventDisplay[i].button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    }
    UseColorsForEventsList(&calendarState->eventsListWindow);
    //  event editor - colors
    calendarState->eventEditor.backgroundColor = GetSingleTheme(colorTheme, "ForegroundForWindow")->clr;
    calendarState->eventEditor.windowColor = GetSingleTheme(colorTheme, "WindowColor")->clr;
    calendarState->eventEditor.windowOutlineColor = GetSingleTheme(colorTheme, "WindowOutlineColor")->clr;
    calendarState->eventEditor.textColor = GetSingleTheme(colorTheme, "WindowNormalText")->clr;
    bttnTheme = GetButtonTheme(colorTheme, "WindowSmallButton");
    SetColorsForButton(&calendarState->eventEditor.closeButton.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    bttnTheme = GetButtonTheme(colorTheme, "WindowEventButton");
    SetColorsForButton(&calendarState->eventEditor.nameField.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    bttnTheme = GetButtonTheme(colorTheme, "SettingsButton");
    SetColorsForButton(&calendarState->eventEditor.begHourOne.increaseValue.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->eventEditor.begHourOne.decreaseValue.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->eventEditor.begHourTwo.increaseValue.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->eventEditor.begHourTwo.decreaseValue.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->eventEditor.begMinOne.increaseValue.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->eventEditor.begMinOne.decreaseValue.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->eventEditor.begMinTwo.increaseValue.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->eventEditor.begMinTwo.decreaseValue.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->eventEditor.endHourOne.increaseValue.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->eventEditor.endHourOne.decreaseValue.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->eventEditor.endHourTwo.increaseValue.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->eventEditor.endHourTwo.decreaseValue.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->eventEditor.endMinOne.increaseValue.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->eventEditor.endMinOne.decreaseValue.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->eventEditor.endMinTwo.increaseValue.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    SetColorsForButton(&calendarState->eventEditor.endMinTwo.decreaseValue.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    bttnTheme = GetButtonTheme(colorTheme, "WindowEventButton");
    SetColorsForButton(&calendarState->eventEditor.notesField.button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    for (int i = 0; i < 3; i++) {
        SetColorsForButton(&calendarState->eventEditor.mainButtons[i].button, bttnTheme->normal, bttnTheme->highlight, bttnTheme->pressed);
    }

    UseColorsForEventEditor(&calendarState->eventEditor);
}

static void TryToDeleteEvent(CalendarState* calendarState) {
    if (IsThereEventToDeleteFromEventEditor(&calendarState->eventEditor)) {
        RemoveEvent(*calendarState->eventEditor.currentEvent,calendarState->events, calendarState->nrOfEvents);
        SetMonthForCalendar(&calendarState->calendar, calendarState->monthSelector.currentYear, calendarState->monthSelector.currentMonth);
    }
}

static void TryToAddSaveEvent(CalendarState* calendarState) {
    if (IsThereEventToAddOrSaveFromEventEditor(&calendarState->eventEditor)) {
        //  add event
        if (calendarState->eventEditor.currentEvent == nullptr) {
            AddEvent(RetrieveEventDataFromEventEditor(&calendarState->eventEditor), calendarState->events, calendarState->nrOfEvents);

            for (int i = 0; i < 6; i++) {
                for (int j = 0; j < 7; j++) {
                    if (calendarState->calendar.tiles[i][j].day == calendarState->eventsListWindow.dayNr) {
                        calendarState->calendar.tiles[i][j].nrOfEvents = calendarState->calendar.tiles[i][j].nrOfEvents + 1;

                        for (int k = 0, m = 0; k < *calendarState->nrOfEvents && m < *calendarState->nrOfEvents; k++) {
                            if ((*calendarState->events)[k].beginYear == calendarState->calendar.tiles[i][j].year &&
                                (*calendarState->events)[k].beginMonth == calendarState->calendar.tiles[i][j].month &&
                                (*calendarState->events)[k].beginDay == calendarState->calendar.tiles[i][j].day ) {
                                calendarState->calendar.tiles[i][j].events[m] = &(*calendarState->events)[k];
                                m++;
                            }
                        }

                        SetTitleForEventsList(&calendarState->eventsListWindow, calendarState->calendar.tiles[i][j].year, calendarState->calendar.tiles[i][j].month, calendarState->calendar.tiles[i][j].day);
                        calendarState->eventsListWindow.nrOfEventsForToday = &calendarState->calendar.tiles[i][j].nrOfEvents;
                        calendarState->eventsListWindow.listOfEventsForToday = *(calendarState->calendar.tiles[i][j].events);

                        SetMonthForCalendar(&calendarState->calendar, calendarState->monthSelector.currentYear, calendarState->monthSelector.currentMonth);

                        RefreshEventsList(&calendarState->eventsListWindow);
                        i = 10;
                        j = 10;
                    }
                }
            }
        }
        //  modify event
        else {
            Event data = RetrieveEventDataFromEventEditor(&calendarState->eventEditor);
            (**calendarState->eventEditor.currentEvent).beginYear = data.beginYear;
            (**calendarState->eventEditor.currentEvent).beginMonth = data.beginMonth;
            (**calendarState->eventEditor.currentEvent).beginDay = data.beginDay;
            (**calendarState->eventEditor.currentEvent).beginHour = data.beginHour;
            (**calendarState->eventEditor.currentEvent).beginMinute = data.beginMinute;
            (**calendarState->eventEditor.currentEvent).endYear = data.endYear;
            (**calendarState->eventEditor.currentEvent).endMonth = data.endMonth;
            (**calendarState->eventEditor.currentEvent).endDay = data.endDay;
            (**calendarState->eventEditor.currentEvent).endHour = data.endHour;
            (**calendarState->eventEditor.currentEvent).endMinute = data.endMinute;

            /*if ((**calendarState->eventEditor.currentEvent).name != nullptr) {
                free((**calendarState->eventEditor.currentEvent).name);
            }*/
            (**calendarState->eventEditor.currentEvent).name = malloc((strlen(data.name) + 1) * sizeof(data.name[0]));
            strcpy((**calendarState->eventEditor.currentEvent).name, data.name);

            (**calendarState->eventEditor.currentEvent).textLinesOfDescription = data.textLinesOfDescription;

            /*if ((**calendarState->eventEditor.currentEvent).description != nullptr) {
                free((**calendarState->eventEditor.currentEvent).description);
            }*/
            (**calendarState->eventEditor.currentEvent).description = malloc((strlen(data.description) + 1) * sizeof(data.description[0]));
            strcpy((**calendarState->eventEditor.currentEvent).description, data.description);

            SetMonthForCalendar(&calendarState->calendar, calendarState->monthSelector.currentYear, calendarState->monthSelector.currentMonth);
            RefreshEventsList(&calendarState->eventsListWindow);
        }
    }
}