#ifndef CALENDAR_EVENT_H
#define CALENDAR_EVENT_H

typedef struct {
    int beginYear;
    int beginMonth;
    int beginDay;
    int beginHour;
    int beginMinute;

    int endYear;
    int endMonth;
    int endDay;
    int endHour;
    int endMinute;

    char* name;
    unsigned int textLinesOfDescription;
    char* description;
}Event;

bool LoadEvents(Event** events, const char* pathName, int* nrOfEvents);
bool AddEvent(Event eventToAdd, Event** eventsArray, int* nrOfEvents);
bool RemoveEvent(Event* eventToRemove, Event** eventsArray, int* nrOfEvents);
bool SaveEvents(Event** events, const char* pathName, int* nrOfEvents);
int CompareEvents(const void *a, const void *b);

#endif //CALENDAR_EVENT_H
