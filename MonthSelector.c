#include "MonthSelector.h"

#include <stdio.h>
#include <time.h>

#include "Date.h"

static void SelectMonth(MonthSelector* sel, int year, int month);

void InitMonthSelector(MonthSelector* sel, Calendar* calendar, Font* font, LanguageTable* langTable, Color normal, Color highlighted, Color pressed, Texture2D* txtrPre, Texture2D* txtrNex) {
    sel->calendar = calendar;
    sel->langTable = langTable;
    sel->currentYear = GetFromToday(DATE_YEAR);
    sel->currentMonth = GetFromToday(DATE_MONTH);

    InitTextField(&sel->yearDisplay, font, sel->yearText);
    InitTextFieldLocalized(&sel->monthDisplay, font, GetLanguageUnit(langTable, MonthNumberToString(sel->currentMonth)));
    InitTextureButton(&sel->previousMonth, sel->position, normal, highlighted, pressed, txtrPre);
    InitTextureButton(&sel->nextMonth, sel->position, normal, highlighted, pressed, txtrNex);
    SetPositionForMonthSelector(sel, sel->position);
    SelectMonth(sel, sel->currentYear, sel->currentMonth);
}

void DrawMonthSelector(MonthSelector* sel) {
    DrawTextField(&sel->yearDisplay);
    DrawTextureButton(&sel->previousMonth);
    DrawTextureButton(&sel->nextMonth);
    DrawTextFieldLocalized(&sel->monthDisplay);
}

void UpdateMonthSelector(MonthSelector* sel, Vector2 mousePosition) {
    UpdateButton(&sel->previousMonth.button, mousePosition);
    UpdateButton(&sel->nextMonth.button, mousePosition);
    if (WasButtonPressed(&sel->previousMonth.button)&& (sel->currentYear > 1 ||(sel-> currentYear == 1 && sel->currentMonth > 1))) {
        SelectMonth(sel, sel->currentYear, sel->currentMonth - 1);
    }
    if (WasButtonPressed(&sel->nextMonth.button) && (sel->currentYear < 9999 ||(sel-> currentYear == 9999 && sel->currentMonth < 12))) {
        SelectMonth(sel, sel->currentYear, sel->currentMonth + 1);
    }
}

void SetPositionForMonthSelector(MonthSelector* sel, Vector2 position) {
    sel->position = position;
    SetDimensionsForTextField(&sel->yearDisplay.setts, sel->position, 75.f, TEXT_LEFT);
    sel->previousMonth.position = (Vector2){sel->position.x + 250, sel->position.y - 32.f};
    sel->previousMonth.button.rect = (Rectangle){sel->previousMonth.position.x, sel->previousMonth.position.y, sel->previousMonth.txtr->width, sel->previousMonth.txtr->height};
    SetDimensionsForTextField(&sel->monthDisplay.setts, (Vector2){sel->position.x + 535, sel->position.y}, 75.f, TEXT_CENTER);
    sel->nextMonth.position = (Vector2){sel->position.x + 790, sel->position.y - 32.f};
    sel->nextMonth.button.rect = (Rectangle){sel->nextMonth.position.x, sel->nextMonth.position.y, sel->nextMonth.txtr->width, sel->nextMonth.txtr->height};
}

static void SelectMonth(MonthSelector* sel, int year, int month) {
    time_t t = time(nullptr);
    struct tm* loc = localtime(&t);
    loc->tm_year = year - 1900;
    loc->tm_mon = month - 1;
    mktime(loc);
    sel->currentYear = loc->tm_year + 1900;
    sel->currentMonth = loc->tm_mon + 1;
    sprintf(sel->yearText, "%d", sel->currentYear);
    sel->monthDisplay.localizedText = GetLanguageUnit(sel->langTable, MonthNumberToString(sel->currentMonth));
    SetMonthForCalendar(sel->calendar, sel->currentYear, sel->currentMonth);
}