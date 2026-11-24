#include "TodayDisplay.h"

#include <stdio.h>
#include <string.h>

#include "Date.h"

void InitTodayDisplay(TodayDisplay* tdyDisplay, LanguageTable* languageTable, Font* font, Vector2 position) {
    sprintf(tdyDisplay->year, "%d", GetFromToday(DATE_YEAR));
    tdyDisplay->monthLang = GetLanguageUnit(languageTable, MonthNumberToString(GetFromToday(DATE_MONTH)));
    sprintf(tdyDisplay->dayNr, "%d", GetFromToday(DATE_DAY));
    tdyDisplay->dayNr[strlen(tdyDisplay->dayNr)] = '.';
    tdyDisplay->dayNr[strlen(tdyDisplay->dayNr) + 1] = 0;
    tdyDisplay->dayOfTheWeekLang = GetLanguageUnit(languageTable, DayOfTheWeekToString(GetFromToday(DATE_DAY_NR)));

    InitTextField(&tdyDisplay->yearText, font, tdyDisplay->year);
    InitTextFieldLocalized(&tdyDisplay->monthText, font, tdyDisplay->monthLang);
    InitTextField(&tdyDisplay->dayText, font, tdyDisplay->dayNr);
    InitTextFieldLocalized(&tdyDisplay->dayOfTheWeekText, font, tdyDisplay->dayOfTheWeekLang);

    SetPositionForTodayDisplay(tdyDisplay, position);


    //  test
    tdyDisplay->yearText.setts.color = BLACK;
    tdyDisplay->yearText.setts.size = 50.f;
    tdyDisplay->monthText.setts.color = BLACK;
    tdyDisplay->monthText.setts.size = 50.f;
    tdyDisplay->dayText.setts.color = BLACK;
    tdyDisplay->dayText.setts.size = 50.f;
    tdyDisplay->dayOfTheWeekText.setts.color = BLACK;
    tdyDisplay->dayOfTheWeekText.setts.size = 50.f;
}

void UpdateTodayDisplay(TodayDisplay* tdyDisplay) {
}

void DrawTodayDisplay(TodayDisplay* tdyDisplay) {
    DrawTextField(&tdyDisplay->yearText);
    DrawTextFieldLocalized(&tdyDisplay->monthText);
    DrawTextField(&tdyDisplay->dayText);
    DrawTextFieldLocalized(&tdyDisplay->dayOfTheWeekText);
}

void SetPositionForTodayDisplay(TodayDisplay* tdyDisplay, Vector2 position) {
    SetDimensionsForTextField(&tdyDisplay->yearText.setts, position, 40, TEXT_LEFT);
    SetDimensionsForTextField(&tdyDisplay->monthText.setts, (Vector2){position.x + 130, position.y}, 40, TEXT_LEFT);
    SetDimensionsForTextField(&tdyDisplay->dayText.setts, (Vector2){position.x, position.y + 60}, 40, TEXT_LEFT);
    SetDimensionsForTextField(&tdyDisplay->dayOfTheWeekText.setts, (Vector2){position.x + 130, position.y + 60}, 40, TEXT_LEFT);
}