#ifndef CALENDAR_TODAYDISPLAY_H
#define CALENDAR_TODAYDISPLAY_H
#include "LanguageTable.h"
#include "TextField.h"

typedef struct{
    char year[7];
    LanguageUnit* monthLang;
    char dayNr[4];
    LanguageUnit* dayOfTheWeekLang;
    TextField yearText;
    TextFieldLocalized monthText;
    TextField dayText;
    TextFieldLocalized dayOfTheWeekText;
    Vector2 position;
}TodayDisplay;

void InitTodayDisplay(TodayDisplay* tdyDisplay, LanguageTable* languageTable, Font* font, Vector2 position);
void UpdateTodayDisplay(TodayDisplay* tdyDisplay);
void DrawTodayDisplay(TodayDisplay* tdyDisplay);
void SetPositionForTodayDisplay(TodayDisplay* tdyDisplay, Vector2 position);

#endif //CALENDAR_TODAYDISPLAY_H
