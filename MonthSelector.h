#ifndef CALENDAR_MONTHSELECTOR_H
#define CALENDAR_MONTHSELECTOR_H
#include "Calendar.h"
#include "TextureButton.h"

typedef struct {
    TextField yearDisplay;
    TextFieldLocalized monthDisplay;
    TextureButton previousMonth;
    TextureButton nextMonth;
    int currentMonth;
    int currentYear;
    Vector2 position;
    LanguageTable* langTable;
    LanguageUnit* monthUnit;
    char yearText[5];
    Calendar* calendar;
}MonthSelector;

void InitMonthSelector(MonthSelector* sel, Calendar* calendar, Font*, LanguageTable* langTable, Color normal, Color highlighted, Color pressed, Texture2D* txtrPre, Texture2D* txtrNex);
void DrawMonthSelector(MonthSelector* sel);
void UpdateMonthSelector(MonthSelector* sel, Vector2 mousePosition);
void SetPositionForMonthSelector(MonthSelector* sel, Vector2 position);

#endif //CALENDAR_MONTHSELECTOR_H
