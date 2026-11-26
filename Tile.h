#ifndef CALENDAR_TILE_H
#define CALENDAR_TILE_H

#define MAX_NUMBER_OF_EVENTS_PER_DAY 10

#include "raylib.h"
#include "Button.h"
#include "Event.h"
#include "TextField.h"
#include "LanguageTable.h"

typedef struct{
    Rectangle rect;
    Button button;
    TextField dayNr;
    Vector2 textOffset;
    Event* events[MAX_NUMBER_OF_EVENTS_PER_DAY];
    int nrOfEvents;
    int year;
    int month;
    int day;
    //

}Tile;

void InitTile(Tile *tile, Rectangle rect, Color normal, Color highlighted, Color pressed, Font* font, char* text);
void DrawTile(Tile *tile, Color eventIndicator);
void SetTextOffsetForTile(Tile *tile, Vector2 textOffset);

#endif //CALENDAR_TILE_H
