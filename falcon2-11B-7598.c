//Falcon2-11B DATASET v1.0 Category: Natural Language Date Converter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100
#define MAX_WEEKDAYS 7
#define MAX_MONTHS 12
#define MAX_YEARS 100

typedef struct {
    char month[MAX_LENGTH];
    char day[MAX_LENGTH];
    char year[MAX_LENGTH];
    char weekday[MAX_LENGTH];
} Date;

void parseDate(Date *date, const char *input) {
    int i;
    for (i = 0; i < MAX_LENGTH; i++) {
        date->month[i] = '\0';
        date->day[i] = '\0';
        date->year[i] = '\0';
        date->weekday[i] = '\0';
    }
    
    if (sscanf(input, "%s %d %d", date->month, &date->day, &date->year)!= 3) {
        printf("Invalid date format\n");
        return;
    }
    
    char weekday[MAX_LENGTH];
    for (i = 0; i < MAX_WEEKDAYS; i++) {
        weekday[i] = '\0';
    }
    
    if (sscanf(input, "%s %d %d", date->weekday, &date->day, &date->year)!= 3) {
        printf("Invalid date format\n");
        return;
    }
    
    int m = atoi(date->month);
    int d = atoi(date->day);
    int y = atoi(date->year);
    int w = atoi(date->weekday);
    
    if (m < 1 || m > 12) {
        printf("Invalid month\n");
        return;
    }
    
    if (d < 1 || d > 31) {
        printf("Invalid day\n");
        return;
    }
    
    if (w < 1 || w > 7) {
        printf("Invalid weekday\n");
        return;
    }
    
    if (y < 1 || y > 100) {
        printf("Invalid year\n");
        return;
    }
    
    if (m < 1 || m > 12) {
        printf("Invalid month\n");
        return;
    }
    
    if (d < 1 || d > 31) {
        printf("Invalid day\n");
        return;
    }
    
    if (w < 1 || w > 7) {
        printf("Invalid weekday\n");
        return;
    }
    
    if (y < 1 || y > 100) {
        printf("Invalid year\n");
        return;
    }
    
    if (m < 1 || m > 12) {
        printf("Invalid month\n");
        return;
    }
    
    if (d < 1 || d > 31) {
        printf("Invalid day\n");
        return;
    }
    
    if (w < 1 || w > 7) {
        printf("Invalid weekday\n");
        return;
    }
    
    if (y < 1 || y > 100) {
        printf("Invalid year\n");
        return;
    }
}

int main() {
    Date date;
    parseDate(&date, "October 12, 2022");
    printf("Month: %s\nDay: %s\nYear: %s\nWeekday: %s\n\n", date.month, date.day, date.year, date.weekday);
    return 0;
}