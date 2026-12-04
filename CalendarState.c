#include "CalendarState.h"
#include <stdio.h>

extern const char* DARK_THEME_PATH;
extern const char* SETTINGS_TEXTURE_PATH;
extern const char* LEFT_ARROW_TEXTURE_PATH;
extern const char* RIGHT_ARROW_TEXTURE_PATH;

static void Update(CalendarState* calendarState, ProgramState* currentProgramState);
static void Draw(CalendarState *calendarState);
void OpenSettings(ProgramState* currentProgramState);
static void UseColorTheme(CalendarState* calendarState, ColorTheme* colorTheme);

void InitCalendarState(CalendarState* calendarState, LanguageTable* languageTable, Settings* settings, Event** events, int* nrOfEvents, ColorTheme* colorTheme, Font* font, char* errorMessage) {
    //  Load texture
    calendarState->settingsTxtr = LoadTexture(SETTINGS_TEXTURE_PATH);      //  TODO: error check
    calendarState->previousMonthTxtr = LoadTexture(LEFT_ARROW_TEXTURE_PATH);  //  TODO: change texture to an arrow
    calendarState->nextMonthTxtr = LoadTexture(RIGHT_ARROW_TEXTURE_PATH);      //  TODO: change texture to an arrow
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
    InitEventEditor(&calendarState->eventEditor, languageTable, font);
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
}

static void Update(CalendarState* calendarState, ProgramState* currentProgramState) {
    //  scaling mouse position
    Vector2 mousePosScaled;
    ScaleMousePosition(&mousePosScaled);

    //  UPDATE
    //  Fullscreen hotkey
    if (IsKeyReleased(KEY_SPACE)) {
        ToggleFullscreen();
        if (!IsWindowFullscreen()) {
            MaximizeWindow();
        }
    }
    if (WasClosedEventsList(&calendarState->eventsListWindow)) {
        calendarState->eventsListWindow.active = false;
        calendarState->eventsListWindow.hidden = true;
    }
    if (WasClosedEventEditor(&calendarState->eventEditor)) {
        calendarState->eventEditor.active = false;
        calendarState->eventEditor.hidden = true;
        calendarState->eventsListWindow.active = true;
        calendarState->eventsListWindow.hidden = false;
    }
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
        DrawEventEditor(&calendarState->eventEditor);   //  TODO:   ####################################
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
    calendarState->settingsButton.button.normal = bttnTheme->normal;
    calendarState->settingsButton.button.highlighted = bttnTheme->highlight;
    calendarState->settingsButton.button.pressed = bttnTheme->pressed;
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
    calendarState->monthSelector.previousMonth.button.normal = bttnTheme->normal;
    calendarState->monthSelector.previousMonth.button.highlighted = bttnTheme->highlight;
    calendarState->monthSelector.previousMonth.button.pressed = bttnTheme->pressed;
    calendarState->monthSelector.nextMonth.button.normal = bttnTheme->normal;
    calendarState->monthSelector.nextMonth.button.highlighted = bttnTheme->highlight;
    calendarState->monthSelector.nextMonth.button.pressed = bttnTheme->pressed;
    //  events list - colors
    calendarState->eventsListWindow.backgroundColor = GetSingleTheme(colorTheme, "ForegroundForWindow")->clr;
    calendarState->eventsListWindow.windowColor = GetSingleTheme(colorTheme, "WindowColor")->clr;
    calendarState->eventsListWindow.windowOutlineColor = GetSingleTheme(colorTheme, "WindowOutlineColor")->clr;
    calendarState->eventsListWindow.titleTextColor = GetSingleTheme(colorTheme, "WindowTitleText")->clr;
    calendarState->eventsListWindow.textColor = GetSingleTheme(colorTheme, "WindowNormalText")->clr;
    bttnTheme = GetButtonTheme(colorTheme, "WindowSmallButton");
    calendarState->eventsListWindow.closeButton.button.normal = bttnTheme->normal;
    calendarState->eventsListWindow.closeButton.button.highlighted = bttnTheme->highlight;
    calendarState->eventsListWindow.closeButton.button.pressed = bttnTheme->pressed;
    calendarState->eventsListWindow.addEventButton.button.normal = bttnTheme->normal;
    calendarState->eventsListWindow.addEventButton.button.highlighted = bttnTheme->highlight;
    calendarState->eventsListWindow.addEventButton.button.pressed = bttnTheme->pressed;
    bttnTheme = GetButtonTheme(colorTheme, "WindowEventButton");
    for (int i = 0; i < MAX_NUMBER_OF_EVENTS_PER_DAY; i++) {
        calendarState->eventsListWindow.eventDisplay[i].button.normal = bttnTheme->normal;
        calendarState->eventsListWindow.eventDisplay[i].button.highlighted = bttnTheme->highlight;
        calendarState->eventsListWindow.eventDisplay[i].button.pressed = bttnTheme->pressed;
    }
    UseColorsForEventsList(&calendarState->eventsListWindow);
    //  event editor - colors
    calendarState->eventEditor.backgroundColor = GetSingleTheme(colorTheme, "ForegroundForWindow")->clr;
    calendarState->eventEditor.windowColor = GetSingleTheme(colorTheme, "WindowColor")->clr;
    calendarState->eventEditor.windowOutlineColor = GetSingleTheme(colorTheme, "WindowOutlineColor")->clr;
    calendarState->eventEditor.textColor = GetSingleTheme(colorTheme, "WindowNormalText")->clr;
    bttnTheme = GetButtonTheme(colorTheme, "WindowSmallButton");
    calendarState->eventEditor.closeButton.button.normal = bttnTheme->normal;
    calendarState->eventEditor.closeButton.button.highlighted = bttnTheme->highlight;
    calendarState->eventEditor.closeButton.button.pressed = bttnTheme->pressed;
    UseColorsForEventEditor(&calendarState->eventEditor);
}