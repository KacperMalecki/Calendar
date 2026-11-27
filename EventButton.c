#include "EventButton.h"

#include <stdio.h>

void InitEventButton(EventButton* eventButton, Font* font, float textSize, float titleSize, Rectangle sizePos, Color normal, Color highlighted, Color pressed, Event** event) {
    eventButton->beginDateText[0] = '\0';
    eventButton->endDateText[0] = '\0';
    eventButton->eventTitleText[0] = '\0';
    //  event
    eventButton->event =  event;
    //  text fields
    InitTextField(&eventButton->beginDate, font, "???");
    SetDimensionsForTextField(&eventButton->beginDate.setts, (Vector2){sizePos.x + sizePos.width * 0.05f, sizePos.y + sizePos.height * 0.1f}, textSize, TEXT_TOPLEFT);
    InitTextField(&eventButton->endDate, font, "???");
    SetDimensionsForTextField(&eventButton->endDate.setts, (Vector2){sizePos.x + sizePos.width * 0.05f, sizePos.y + sizePos.height * 0.9f}, textSize, TEXT_BOTTOMLEFT);
    InitTextField(&eventButton->eventTitle, font, "???");
    SetDimensionsForTextField(&eventButton->eventTitle.setts, (Vector2){sizePos.x + sizePos.width * 0.95f, sizePos.y + sizePos.height * 0.5f}, titleSize, TEXT_RIGHT);
    //  button
    InitButton(&eventButton->button, sizePos, normal, highlighted, pressed);

    SetEventInfoForEventButton(eventButton, event);
}

void DrawEventButton(EventButton* eventButton) {
    Rectangle* rect = &eventButton->button.rect;
    DrawRectangle(rect->x, rect->y, rect->width, rect->height, eventButton->button.currentClr);
    DrawTextField(&eventButton->beginDate);
    DrawTextField(&eventButton->endDate);
    DrawTextField(&eventButton->eventTitle);
}

void UpdateEventButton(EventButton* eventButton, Vector2 mousePosition) {
    UpdateButton(&eventButton->button, mousePosition);
}

void SetEventInfoForEventButton(EventButton* eventButton, Event** event) {
    eventButton->event = event;
    if (event == nullptr) {
        eventButton->beginDateText[0] = '\0';
        eventButton->endDateText[0] = '\0';
        eventButton->eventTitleText[0] = '\0';
    }
    else {
        eventButton->beginDateText[0] = (char)('0' + (*event)->beginHour/10);
        eventButton->beginDateText[1] = (char)('0' + (*event)->beginHour%10);
        eventButton->beginDateText[2] = ':';
        eventButton->beginDateText[3] = (char)('0' + (*event)->beginMinute/10);
        eventButton->beginDateText[4] = (char)('0' + (*event)->beginMinute%10);
        eventButton->beginDateText[5] = '\0';

        eventButton->endDateText[0] = (char)('0' + (*event)->endHour/10);
        eventButton->endDateText[1] = (char)('0' + (*event)->endHour%10);
        eventButton->endDateText[2] = ':';
        eventButton->endDateText[3] = (char)('0' + (*event)->endMinute/10);
        eventButton->endDateText[4] = (char)('0' + (*event)->endMinute%10);
        eventButton->endDateText[5] = '\0';

        sprintf(eventButton->eventTitleText, "%s", (*event)->name);
    }
    eventButton->beginDate.text = eventButton->beginDateText;
    eventButton->endDate.text = eventButton->endDateText;
    eventButton->eventTitle.text = eventButton->eventTitleText;
}