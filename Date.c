#include "Date.h"
#include <stdio.h>
#include "Utilities.h"

int GetCurrentYear() {              //  IS IT NEEDED?????????????
    time_t today = time(nullptr);
    struct tm *localTime = localtime(&today);
    int currentYear;
    return currentYear;
}

int GetFromToday(DateType type) {
    return GetFromSpecificDay(type, time(nullptr));
}

int GetFromSpecificDay(DateType type, time_t time) {
    int value = 0;
    struct tm *localTime = localtime(&time);
    switch (type) {
        case DATE_YEAR: value = localTime->tm_year + 1900; break;
        case DATE_MONTH: value = localTime->tm_mon + 1; break;
        case DATE_DAY: value = localTime->tm_mday; break;
        case DATE_WEEK_NR:
            //      TODO
            char buffer[3];
            // %V gives ISO 8601 week number (01-53)
            strftime(buffer, sizeof(buffer), "%V", localTime);
            printf("%s", buffer);
            fflush(stdout);
            value = (int)buffer[0];
            break;
        case DATE_DAY_NR: value = (localTime->tm_wday == 0)?7:localTime->tm_wday; break;
        case DATE_HOUR: value = localTime->tm_hour; break;
        case DATE_MINUTE: value = localTime->tm_min; break;
        case DATE_SECOND: value = localTime->tm_sec; break;
        default: value = -1; break;
    }
    return value;
}

int GetWeekNumber(FirstDayOfTheWeek type, time_t ref) {
    int weekNumber = 1;
    //  first occurrence
    int FOday;
    time_t today = ref, firstOccurrence = ref;
    struct tm *loc = localtime(&firstOccurrence);
    loc->tm_mon = 0;
    loc->tm_mday = 1;
    mktime(loc);
    for (int i = 0; i < 7; i++) {
        switch (type) {
            case FDW_SATURDAY:
                if (loc->tm_wday == 6) {
                    i = 7;
                }
                break;
            case FDW_SUNDAY:
                if (loc->tm_wday == 0) {
                    i = 7;
                }
                break;
            case FDW_MONDAY:
                if (loc->tm_wday == 1) {
                    i = 7;
                }
                break;
        }
        if (i != 7) {
            loc->tm_mday++;
            mktime(loc);
        }
    }
    FOday = loc->tm_yday;
    loc = localtime(&today);
    mktime(loc);
    //  calculation
    if (FOday == 0) {
        weekNumber = loc->tm_yday / 7 + 1;
    }
    else {
        weekNumber = (loc->tm_yday < FOday)?1: ((loc->tm_yday - FOday) / 7 + 2);
    }
    return weekNumber;
}

struct tm GetFirstDayFromTheCalendarPage(FirstDayOfTheWeek type, int year, int month) {
    struct tm firstDay = {};
    firstDay.tm_year = year - 1900;
    firstDay.tm_mon = month - 1;
    firstDay.tm_mday = 1;
    mktime(&firstDay);
    switch (type) {
        case FDW_SATURDAY:  firstDay.tm_mday -= (firstDay.tm_wday == 6)? 0: (firstDay.tm_wday + 1);     break;
        case FDW_SUNDAY:    firstDay.tm_mday -= firstDay.tm_wday;                                   break;
        case FDW_MONDAY:    firstDay.tm_mday -= (firstDay.tm_wday == 0)? 6: (firstDay.tm_wday - 1);     break;
    }
    mktime(&firstDay);
    return firstDay;
}

const char* DayOfTheWeekToString(int dayOfTheWeek) {
    dayOfTheWeek = ClampInt(dayOfTheWeek, 1, 7);
    char* result = nullptr;
    switch (dayOfTheWeek) {
        case 1: result = "Monday"; break;
        case 2: result = "Tuesday"; break;
        case 3: result = "Wednesday"; break;
        case 4: result = "Thursday"; break;
        case 5: result = "Friday"; break;
        case 6: result = "Saturday"; break;
        case 7: result = "Sunday"; break;
    }
    return result;
}
const char* MonthNumberToString(int monthNumber) {
    monthNumber = ClampInt(monthNumber, 1, 12);
    char* result = nullptr;
    switch (monthNumber) {
        case 1: result = "January"; break;
        case 2: result = "February"; break;
        case 3: result = "March"; break;
        case 4: result = "April"; break;
        case 5: result = "May"; break;
        case 6: result = "June"; break;
        case 7: result = "July"; break;
        case 8: result = "August"; break;
        case 9: result = "September"; break;
        case 10: result = "October"; break;
        case 11: result = "November"; break;
        case 12: result = "December"; break;
    }
    return result;
}