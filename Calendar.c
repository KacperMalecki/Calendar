#include "Calendar.h"

#include <stdio.h>
#include <time.h>

#include "Date.h"
#include "raylib.h"

static void FillWeekNumbers(Calendar *calendar, int year, int month);
static void FillDayNumbers(Calendar *calendar, int year, int month);
static void LoadEventsIntoCalendar(Calendar* calendar, int year, int month);

void InitCalendar(Calendar *calendar, LanguageTable *languageTable, Font* font, Event** events, int* numberOfEvents) {
    Vector2 tileSize = calendar->tileSize;
    Vector2 calPos = calendar->position;
    Vector2 spacing = calendar->spacing;

    calendar->font = font;
    calendar->events = events;
    calendar->numberOfEvents = numberOfEvents;

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            //InitButton(&(calendar->tiles[i][j].button), (Rectangle){},
            InitTile(&calendar->tiles[i][j], (Rectangle){calPos.x + (float)j * tileSize.x + (float)j *spacing.x,
            calPos.y + (float)i * tileSize.y + (float)i *spacing.y,
            tileSize.x, tileSize.y}, calendar->normalDayClr, calendar->highlightedDayClr, calendar->pressedDayClr, font, "??.");
            calendar->tiles[i][j].dayNr.setts.size = calendar->fontSize;
            SetTextOffsetForTile(&calendar->tiles[i][j], calendar->textOffsetForWeekNumbers);
        }
    }

    //  setting up calendar for current month
    time_t today = time(nullptr);
    struct tm *loc = localtime(&today);
    SetMonthForCalendar(calendar, loc->tm_year + 1900, loc->tm_mon + 1);

    ReloadLanguage(calendar, languageTable);

    //  rows desc
    for (int i = 0; i < 6; i++) {
        InitTextField(&calendar->rowsDesc[i], calendar->font, calendar->weekNumbers[i]);
        SetDimensionsForTextField(&calendar->rowsDesc[i].setts, (Vector2){calPos.x - 5.f, calPos.y + tileSize.y / 2 + (float)i * (tileSize.y + spacing.y)}, 50.f, TEXT_RIGHT);
    }
    //  columns desc
    int firstDayOfTheWeek = 0;
    switch (calendar->fdw) {
        case FDW_SATURDAY:  firstDayOfTheWeek = 5;  break;
        case FDW_SUNDAY:    firstDayOfTheWeek = 6;  break;
        case FDW_MONDAY:    firstDayOfTheWeek = 0;  break;
        default:            firstDayOfTheWeek = 0;  break;
    }
    for (int i = 0; i < 7; i++) {
        InitTextFieldLocalized(&calendar->columnsDesc[i], calendar->font, calendar->dayName[(firstDayOfTheWeek + i) % 7]);
        SetDimensionsForTextField(&calendar->columnsDesc[i].setts, (Vector2){calPos.x + i * (tileSize.x +spacing.x), calPos.y - tileSize.y / 5}, 30.f, TEXT_LEFT);
    }
}

void DrawCalendar(Calendar *calendar, Font* font) {
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            DrawTile(&calendar->tiles[i][j], calendar->eventClr);
        }
    }
    for (int i = 0; i < 6; i++) {
        DrawTextField(&calendar->rowsDesc[i]);
    }
    for (int i = 0; i < 7; i++) {
        DrawTextFieldLocalized(&calendar->columnsDesc[i]);
    }
}

void UpdateCalendar(Calendar *calendar, Vector2 mousePosition) {
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            UpdateButton(&(calendar->tiles[i][j].button), mousePosition);
        }
    }
}

void ReloadLanguage(Calendar *calendar, LanguageTable *languageTable) {
    //  days of the week
    calendar->dayName[0] = GetLanguageUnit(languageTable, "Monday");
    calendar->dayName[1] = GetLanguageUnit(languageTable, "Tuesday");
    calendar->dayName[2] = GetLanguageUnit(languageTable, "Wednesday");
    calendar->dayName[3] = GetLanguageUnit(languageTable, "Thursday");
    calendar->dayName[4] = GetLanguageUnit(languageTable, "Friday");
    calendar->dayName[5] = GetLanguageUnit(languageTable, "Saturday");
    calendar->dayName[6] = GetLanguageUnit(languageTable, "Sunday");
    //  months
    calendar->monthsName[0] = GetLanguageUnit(languageTable, "January");
    calendar->monthsName[1] = GetLanguageUnit(languageTable, "February");
    calendar->monthsName[2] = GetLanguageUnit(languageTable, "March");
    calendar->monthsName[3] = GetLanguageUnit(languageTable, "April");
    calendar->monthsName[4] = GetLanguageUnit(languageTable, "May");
    calendar->monthsName[5] = GetLanguageUnit(languageTable, "June");
    calendar->monthsName[6] = GetLanguageUnit(languageTable, "July");
    calendar->monthsName[7] = GetLanguageUnit(languageTable, "August");
    calendar->monthsName[8] = GetLanguageUnit(languageTable, "September");
    calendar->monthsName[9] = GetLanguageUnit(languageTable, "October");
    calendar->monthsName[10] = GetLanguageUnit(languageTable, "November");
    calendar->monthsName[11] = GetLanguageUnit(languageTable, "December");
}

void SetMonthForCalendar(Calendar* calendar, int year, int month) {
    FillDayNumbers(calendar, year, month);
    FillWeekNumbers(calendar, year, month);
    LoadEventsIntoCalendar(calendar, year, month);
}

void SetTextColorsForCalendar(Calendar* calendar, Color externalTextClr, Color internalTextClr) {
    //  tiles text
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            calendar->tiles[i][j].dayNr.setts.color = internalTextClr;
        }
    }
    //  columns and rows desc text
    for (int i = 0; i < 7; i++) {
        calendar->columnsDesc[i].setts.color = externalTextClr;
        if (i < 6) {
            calendar->rowsDesc[i].setts.color = externalTextClr;
        }
    }
}

static void FillWeekNumbers(Calendar *calendar, int year, int month) {
    int weekNumber;
    struct tm first = GetFirstDayFromTheCalendarPage(calendar->fdw, year, month);
    for (int i = 0, j; i < 6; i++) {
        weekNumber = GetWeekNumber(calendar->fdw, mktime(&first));
        if (first.tm_year + 1900 != year) {
            weekNumber = 1;
        }
        sprintf(calendar->weekNumbers[i], "%d", weekNumber);
        j = (weekNumber > 9) ? 1 : 0;
        calendar->weekNumbers[i][j+1] = '.';
        calendar->weekNumbers[i][j+2] = 0;
        first.tm_mday += 7;
    }
}

static void FillDayNumbers(Calendar *calendar, int year, int month) {
    time_t today = time(nullptr);
    struct tm *loc = localtime(&today);
    loc->tm_mon = month - 1;
    loc->tm_year = year - 1900;
    loc->tm_mday = 1;
    mktime(loc);
    int currentMonth = loc->tm_mon;
    switch (calendar->fdw) {
        case FDW_SATURDAY:  loc->tm_mday -= (loc->tm_wday == 6)? 0: (loc->tm_wday + 1);     break;
        case FDW_SUNDAY:    loc->tm_mday -= loc->tm_wday;                                   break;
        case FDW_MONDAY:    loc->tm_mday -= (loc->tm_wday == 0)? 6: (loc->tm_wday - 1);     break;
    }
    mktime(loc);
    for (int i = 0; i < 6; i++) {
        for (int j = 0, k = 0; j < 7; j++) {
            calendar->tiles[i][j].year = loc->tm_year + 1900;
            calendar->tiles[i][j].month = loc->tm_mon + 1;
            calendar->tiles[i][j].day = loc->tm_mday;
            //  set number
            calendar->tilesText[i][j][0] = 0;
            k = loc->tm_mday;
            sprintf(calendar->tilesText[i][j], "%d", k);
            k = (k > 9) ? 2 : 1;
            calendar->tilesText[i][j][k] = '.';
            calendar->tilesText[i][j][k + 1] = 0;
            calendar->tiles[i][j].dayNr.text = calendar->tilesText[i][j];
            //  set color
            if (loc->tm_wday != 0 && loc->tm_wday != 6) {
                calendar->tiles[i][j].button.normal = (currentMonth == loc->tm_mon)?calendar->normalDayClr:calendar->normalOutDayClr;
                calendar->tiles[i][j].button.highlighted = (currentMonth == loc->tm_mon)?calendar->highlightedDayClr:calendar->normalOutDayClr;
                calendar->tiles[i][j].button.pressed = (currentMonth == loc->tm_mon)?calendar->pressedDayClr:calendar->normalOutDayClr;
            }
            else {
                calendar->tiles[i][j].button.normal = (currentMonth == loc->tm_mon)?calendar->weekendDayClr:calendar->weekendOutDayClr;
                calendar->tiles[i][j].button.highlighted = (currentMonth == loc->tm_mon)?calendar->weekendHighlightedDayClr:calendar->weekendOutDayClr;
                calendar->tiles[i][j].button.pressed = (currentMonth == loc->tm_mon)?calendar->weekendPressedDayClr:calendar->weekendOutDayClr;
            }
            ReloadButtonColor(&calendar->tiles[i][j].button);
            loc->tm_mday++;
            mktime(loc);
        }
    }
}

static void LoadEventsIntoCalendar(Calendar* calendar, int year, int month) {
    //  TODO:
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            calendar->tiles[i][j].nrOfEvents = 0;
            if (calendar->tiles[i][j].year == year && calendar->tiles[i][j].month == month) {
                for (int k = 0; k < *calendar->numberOfEvents; k++) {
                    if (calendar->tiles[i][j].nrOfEvents < MAX_NUMBER_OF_EVENTS_PER_DAY && (*calendar->events)[k].beginYear == year && (*calendar->events)[k].beginMonth == month &&  (*calendar->events)[k].beginDay == calendar->tiles[i][j].day) {
                        calendar->tiles[i][j].events[calendar->tiles[i][j].nrOfEvents++] = &(*calendar->events)[k];
                    }
                }
            }
        }
    }
}