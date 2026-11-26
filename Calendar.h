#ifndef CALENDAR_CALENDAR_H
#define CALENDAR_CALENDAR_H

#include "Tile.h"
#include "LanguageTable.h"
#include "Settings.h"

typedef struct{
    Vector2 position;
    Vector2 tileSize;
    Vector2 spacing;    //  spacing between tiles
    Color normalDayClr;
    Color highlightedDayClr;
    Color pressedDayClr;
    Color weekendDayClr;
    Color weekendHighlightedDayClr;
    Color weekendPressedDayClr;
    Color normalOutDayClr;
    Color weekendOutDayClr;
    Font* font;
    float fontSize;
    char weekNumbers[6][4];     //  rows description
    Vector2 textOffsetForWeekNumbers;
    LanguageUnit *dayName[7];       //  days of the week
    LanguageUnit *monthsName[12];   //  months
    FirstDayOfTheWeek fdw;
    Color eventClr;
    Event** events;
    int *numberOfEvents;

    TextField rowsDesc[6];
    TextFieldLocalized columnsDesc[7];
    Tile tiles[6][7];
    char tilesText[6][7][4];

}Calendar;

void InitCalendar(Calendar *calendar, LanguageTable* languageTable, Font* font, Event** events, int* numberOfEvents);
void DrawCalendar(Calendar *calendar, Font* font);
void UpdateCalendar(Calendar *calendar, Vector2 mousePosition);
void ReloadLanguage(Calendar *calendar, LanguageTable *languageTable);
void SetMonthForCalendar(Calendar* calendar, int year, int month);
void SetTextColorsForCalendar(Calendar* calendar, Color externalTextClr, Color internalTextClr);

#endif //CALENDAR_CALENDAR_H
