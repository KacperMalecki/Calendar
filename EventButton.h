#ifndef CALENDAR_EVENTBUTTON_H
#define CALENDAR_EVENTBUTTON_H
#include "Button.h"
#include "Event.h"
#include "TextField.h"

typedef struct {
    TextField beginDate;
    char beginDateText[6];
    TextField endDate;
    char endDateText[6];
    TextField eventTitle;
    char eventTitleText[64];
    Button button;
    Event** event;
}EventButton;

void InitEventButton(EventButton* eventButton, Font* font, float textSize, float titleSize, Rectangle sizePos, Color normal, Color highlighted, Color pressed, Event** event);
void DrawEventButton(EventButton* eventButton);
void UpdateEventButton(EventButton* eventButton, Vector2 mousePosition);
void SetEventInfoForEventButton(EventButton* eventButton, Event** event);

#endif //CALENDAR_EVENTBUTTON_H
