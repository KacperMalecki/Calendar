#include "Calendar.h"

#include <stdio.h>
#include <time.h>

#include "Date.h"
#include "raylib.h"

static void FillWeekNumbers(Calendar *calendar);
static void FillDayNumbers(Calendar *calendar);

void InitCalendar(Calendar *calendar, LanguageTable *languageTable, Font* font) {
    Vector2 tileSize = calendar->tileSize;
    Vector2 calPos = calendar->position;
    Vector2 spacing = calendar->spacing;

    calendar->font = font;

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            //InitButton(&(calendar->tiles[i][j].button), (Rectangle){},
            InitTile(&calendar->tiles[i][j], (Rectangle){calPos.x + (float)j * tileSize.x + (float)j *spacing.x,
            calPos.y + (float)i * tileSize.y + (float)i *spacing.y,
            tileSize.x, tileSize.y}, calendar->normalDayClr, calendar->highlightedDayClr, calendar->pressedDayClr, font, "??.");
            calendar->tiles[i][j].dayNr.setts.size = calendar->fontSize;
            SetTextOffsetForTile(&calendar->tiles[i][j], calendar->textOffsetForWeekNumbers);
                //(Color){150,150,150,255}, (Color){120,120,120,255}, (Color){90,90,90,255}); //  TEST TEST TEST
            /*if ((i + j) % 2 == 0) {                     //  TEST TEST TEST TEST TEST TEST
                calendar->tiles[i][j].color = RED;      //  TEST TEST TEST TEST TEST TEST
            }
            else
                calendar->tiles[i][j].color = BLUE;*/     //  TEST TEST TEST TEST TEST TEST
        }
    }
    FillWeekNumbers(calendar);
    FillDayNumbers(calendar);

    ReloadLanguage(calendar, languageTable);

    //  rows desc
    for (int i = 0; i < 6; i++) {
        InitTextField(&calendar->rowsDesc[i], calendar->font, calendar->weekNumbers[i]);
        SetDimensionsForTextField(&calendar->rowsDesc[i].setts, (Vector2){calPos.x - 5.f, calPos.y + tileSize.y / 2 + (float)i * (tileSize.y + spacing.y)}, 50.f, TEXT_RIGHT);
        calendar->rowsDesc[i].setts.color = BLACK;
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
        calendar->columnsDesc[i].setts.color = BLACK;
    }
}

void DrawCalendar(Calendar *calendar, Font* font) {
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            DrawTile(&calendar->tiles[i][j]);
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

static void FillWeekNumbers(Calendar *calendar) {
    int weekNumber = GetFromToday(DATE_WEEK_NR);
    for (int i = 0, j; i < 6; i++) {
        sprintf(calendar->weekNumbers[i], "%d", weekNumber);
        j = (weekNumber > 9) ? 1 : 0;
        calendar->weekNumbers[i][j+1] = '.';
        calendar->weekNumbers[i][j+2] = 0;

    }
}

static void FillDayNumbers(Calendar *calendar) {
    time_t today = time(nullptr);
    struct tm *loc = localtime(&today);
    int currentMonth = loc->tm_mon;
    loc->tm_mday = 1;
    mktime(loc);
    switch (calendar->fdw) {
        case FDW_SATURDAY:  loc->tm_mday -= (loc->tm_wday == 6)? 0: (loc->tm_wday + 1);     break;
        case FDW_SUNDAY:    loc->tm_mday -= loc->tm_wday;                                   break;
        case FDW_MONDAY:    loc->tm_mday -= (loc->tm_wday == 0)? 6: (loc->tm_wday - 1);     break;
    }
    mktime(loc);
    for (int i = 0; i < 6; i++) {
        for (int j = 0, k = 0; j < 7; j++) {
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