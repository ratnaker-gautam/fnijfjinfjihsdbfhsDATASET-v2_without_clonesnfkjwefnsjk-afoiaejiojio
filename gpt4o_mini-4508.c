//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 100

void current_date(char *buffer) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buffer, SIZE, "%Y-%m-%d", tm_info);
}

void next_weekday(struct tm *date, int weekday) {
    int days_ahead = (weekday - date->tm_wday + 7) % 7;
    if (days_ahead == 0) days_ahead = 7;  // Ensure we move to the next week
    date->tm_mday += days_ahead;
    mktime(date);
}

void parse_date(const char *input, char *output) {
    struct tm date = {0};
    char day_name[SIZE];
    char month_name[SIZE];
    int day, year;
    
    if (sscanf(input, "today") == 0) {
        current_date(output);
        return;
    } 
    
    if (sscanf(input, "tomorrow") == 1) {
        time_t t = time(NULL);
        struct tm *tm_info = localtime(&t);
        tm_info->tm_mday += 1;
        mktime(tm_info);
        strftime(output, SIZE, "%Y-%m-%d", tm_info);
        return;
    } 
    
    if (sscanf(input, "next %s", day_name) == 1) {
        if (strcmp(day_name, "monday") == 0) 
            next_weekday(&date, 1);
        else if (strcmp(day_name, "tuesday") == 0) 
            next_weekday(&date, 2);
        else if (strcmp(day_name, "wednesday") == 0) 
            next_weekday(&date, 3);
        else if (strcmp(day_name, "thursday") == 0) 
            next_weekday(&date, 4);
        else if (strcmp(day_name, "friday") == 0) 
            next_weekday(&date, 5);
        else if (strcmp(day_name, "saturday") == 0) 
            next_weekday(&date, 6);
        else if (strcmp(day_name, "sunday") == 0) 
            next_weekday(&date, 0);
        else {
            strcpy(output, "Invalid day of the week.");
            return;
        }
        mktime(&date);
        strftime(output, SIZE, "%Y-%m-%d", &date);
        return;
    }
    
    if (sscanf(input, "%s %d, %d", month_name, &day, &year) == 3) {
        if (strcmp(month_name, "January") == 0) date.tm_mon = 0;
        else if (strcmp(month_name, "February") == 0) date.tm_mon = 1;
        else if (strcmp(month_name, "March") == 0) date.tm_mon = 2;
        else if (strcmp(month_name, "April") == 0) date.tm_mon = 3;
        else if (strcmp(month_name, "May") == 0) date.tm_mon = 4;
        else if (strcmp(month_name, "June") == 0) date.tm_mon = 5;
        else if (strcmp(month_name, "July") == 0) date.tm_mon = 6;
        else if (strcmp(month_name, "August") == 0) date.tm_mon = 7;
        else if (strcmp(month_name, "September") == 0) date.tm_mon = 8;
        else if (strcmp(month_name, "October") == 0) date.tm_mon = 9;
        else if (strcmp(month_name, "November") == 0) date.tm_mon = 10;
        else if (strcmp(month_name, "December") == 0) date.tm_mon = 11;
        else {
            strcpy(output, "Invalid month name.");
            return;
        }
        date.tm_mday = day;
        date.tm_year = year - 1900;
        if (mktime(&date) == -1) {
            strcpy(output, "Invalid date.");
            return;
        }
        strftime(output, SIZE, "%Y-%m-%d", &date);
        return;
    }
    
    strcpy(output, "Unrecognized date format.");
}

int main() {
    char input[SIZE];
    char output[SIZE];

    printf("Enter a date in natural language (e.g., 'next Friday', 'July 4, 2023', 'today', 'tomorrow'): ");
    fgets(input, SIZE, stdin);
    input[strcspn(input, "\n")] = 0;  // Remove trailing newline

    parse_date(input, output);
    
    printf("Converted date: %s\n", output);
    return 0;
}