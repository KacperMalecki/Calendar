#include "Event.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "raylib.h"

//static void CopyEventData(Event *source, Event *destination);

bool LoadEvents(Event** events, const char* pathName, int* nrOfEvents) {
    bool result = true;
    if (pathName == nullptr) {
        result = false;
    }
    else {
        FILE* file = fopen(pathName, "r");
        if (file == nullptr) {
            result = false;
        }
        else {
            char buffer[64] = "";
            *nrOfEvents = 0;

            fscanf(file, "%d", nrOfEvents);
            *events = malloc(*nrOfEvents * sizeof(Event));
            //*(*events)[0].description = "";
            for (int i = 0; i < *nrOfEvents && result; i++) {
                //  begin and end time for an event
                fscanf(file, "%d%d%d%d%d%d%d%d%d%d",
                                &(*events)[i].beginYear,
                                &(*events)[i].beginMonth,
                                &(*events)[i].beginDay,
                                &(*events)[i].beginHour,
                                &(*events)[i].beginMinute,
                                &(*events)[i].endYear,
                                &(*events)[i].endMonth,
                                &(*events)[i].endDay,
                                &(*events)[i].endHour,
                                &(*events)[i].endMinute);
                //  skip new line
                if (fgets(buffer, sizeof(buffer), file) == nullptr) {
                    result = false;
                }
                //  event name
                buffer[0] = '\0';
                if (fgets(buffer, sizeof(buffer), file) == nullptr) {
                    result = false;
                }
                else {
                    buffer[strcspn(buffer, "\n")] = '\0';
                    (*events)[i].name = malloc((strlen(buffer) + 1) * sizeof(buffer[0]));
                    strcpy((*events)[i].name, buffer);
                }
                //  event notes
                (*events)[i].description = nullptr;
                fscanf(file, "%d", &(*events)[i].textLinesOfDescription);

                //  skip new line
                if (fgets(buffer, sizeof(buffer), file) == nullptr) {
                    result = false;
                }
                for (int j = 0; j < (*events)[i].textLinesOfDescription; j++) {
                    buffer[0] = '\0';
                    if (fgets(buffer, sizeof(buffer), file) == nullptr) {
                        result = false;
                    }
                    else {
                        if (j == (*events)[i].textLinesOfDescription - 1) {
                            buffer[strcspn(buffer, "\n")] = '\0';
                        }
                        if ((*events)[i].description == nullptr) {
                            (*events)[i].description = malloc((strlen(buffer) + 1) * sizeof(buffer[0]));
                            strcpy((*events)[i].description, buffer);
                        }
                        else {
                            (*events)[i].description = realloc((*events)[i].description, (strlen((*events)[i].description) + 1) * sizeof((*events)[i].description[0]) + (strlen(buffer) + 1) * sizeof(buffer[0]));
                            strcat((*events)[i].description, buffer);
                        }
                    }
                }
            }
            //  sort events
            if (*nrOfEvents > 1) {
                qsort(*events, *nrOfEvents, sizeof(Event), CompareEvents);
            }
            fclose(file);
        }
    }
    return result;
}

bool AddEvent(Event eventToAdd, Event** eventsArray, int* nrOfEvents) {
    bool result = true;
    if (*nrOfEvents == 0) {
        *nrOfEvents = 1;
        if (*eventsArray == nullptr) {
            *eventsArray = malloc(*nrOfEvents * sizeof(Event));
        }
        //(*eventsArray)[0] = eventToAdd;
        (*eventsArray)[*nrOfEvents - 1] = eventToAdd;
        (*eventsArray)[*nrOfEvents - 1].name = malloc((strlen(eventToAdd.name) + 1) * sizeof(eventToAdd.name[0]));
        strcpy((*eventsArray)[*nrOfEvents - 1].name, eventToAdd.name);
    }
    else {
        *nrOfEvents += 1;
        *eventsArray = realloc(*eventsArray, *nrOfEvents * sizeof(Event));
        (*eventsArray)[*nrOfEvents - 1] = eventToAdd;
        (*eventsArray)[*nrOfEvents - 1].name = malloc((strlen(eventToAdd.name) + 1) * sizeof(eventToAdd.name[0]));
        strcpy((*eventsArray)[*nrOfEvents - 1].name, eventToAdd.name);
        //  sort events
        if (*nrOfEvents > 1) {
            qsort(*eventsArray, *nrOfEvents, sizeof(Event), CompareEvents);
        }
    }
    return result;
}

bool RemoveEvent(Event* eventToRemove, Event** eventsArray, int* nrOfEvents) {
    bool result = false;
    for (int i = 0; i < *nrOfEvents; i++) {
        if (result == true) {
            (*eventsArray)[i - 1] = (*eventsArray)[i];
        }
        else if (&(*eventsArray)[i] == eventToRemove) {
            result = true;
        }
    }
    if (result) {
        *nrOfEvents -= 1;
        if (*nrOfEvents == 0) {
            free(*eventsArray);
            *eventsArray = nullptr;
        }
    }
    return result;
}

bool SaveEvents(Event** events, const char* pathName, int* nrOfEvents) {
    bool result = true;

    if (!FileExists(pathName)) {
        result = false;
    }
    else {
        FILE* file = fopen(pathName, "w");
        if (file == nullptr) {
            result = false;
        }
        else {
            fprintf(file, "%d\n", *nrOfEvents);
            for (int i = 0; i < *nrOfEvents && result; i++) {
                fprintf(file, "%d %d %d %d %d %d %d %d %d %d\n",
                    (*events)[i].beginYear, (*events)[i].beginMonth, (*events)[i].beginDay, (*events)[i].beginHour, (*events)[i].beginMinute,
                    (*events)[i].endYear, (*events)[i].endMonth, (*events)[i].endDay, (*events)[i].endHour, (*events)[i].endMinute);
                fprintf(file, "%s\n", (*events)[i].name);
                fprintf(file, "%d\n", (*events)[i].textLinesOfDescription);
                if ((*events)[i].textLinesOfDescription > 0) {
                    fprintf(file, "%s\n", (*events)[i].description);
                }
            }
            fclose(file);
        }
    }
    return result;
}

int CompareEvents(const void *a, const void *b) {
    Event x = *(const Event *)a;
    Event y = *(const Event *)b;
    long long first = x.beginYear * 100000000 + x.beginMonth * 1000000 + x.beginDay * 10000 + x.beginHour * 100 + x.beginMinute;
    long long second = y.beginYear * 100000000 + y.beginMonth * 1000000 + y.beginDay * 10000 + y.beginHour * 100 + y.beginMinute;

    if (first < second)
        return -1;
    if (first > second)
        return 1;
    return 0;
}

/*static void CopyEventData(Event *source, Event *destination) {
    destination->beginYear = source->beginYear;
    destination->beginMonth = source->beginMonth;
    destination->beginDay = source->beginDay;
    destination->beginHour = source->beginHour;
    destination->beginMinute = source->beginMinute;
    destination->endYear = source->endYear;
    destination->endMonth = source->endMonth;
    destination->endDay = source->endDay;
    destination->endHour = source->endHour;
    destination->endMinute = source->endMinute;

    destination->name = malloc((strlen(source->name) + 1) * sizeof(source->name[0]));
    strcpy(destination->name, source->name);

    destination->textLinesOfDescription = source->textLinesOfDescription;

    destination->description = malloc((strlen(source->description) + 1) * sizeof(source->description[0]));
    strcpy(destination->description, source->description);
}*/