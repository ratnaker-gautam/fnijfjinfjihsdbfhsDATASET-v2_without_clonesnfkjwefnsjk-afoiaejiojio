//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <time.h>

#define BUFFER_SIZE 100

void parse_and_convert_date(const char *input) {
    struct tm date_info = {0};
    time_t now = time(NULL);
    localtime_r(&now, &date_info);
    
    // Handle natural language input
    if (strstr(input, "today")) {
        // Today is already set in date_info
    } else if (strstr(input, "tomorrow")) {
        date_info.tm_mday++;
    } else if (strstr(input, "yesterday")) {
        date_info.tm_mday--;
    } else {
        char *day_str = strstr(input, "next ");
        char *day_of_week = NULL;
        if (day_str) {
            day_of_week = day_str + 5; // Skip the "next "
        }
        
        // Identify the day of week
        if (day_of_week) {
            if (strstr(day_of_week, "monday")) {
                date_info.tm_wday = 0; // Monday
            } else if (strstr(day_of_week, "tuesday")) {
                date_info.tm_wday = 1; // Tuesday
            } else if (strstr(day_of_week, "wednesday")) {
                date_info.tm_wday = 2; // Wednesday
            } else if (strstr(day_of_week, "thursday")) {
                date_info.tm_wday = 3; // Thursday
            } else if (strstr(day_of_week, "friday")) {
                date_info.tm_wday = 4; // Friday
            } else if (strstr(day_of_week, "saturday")) {
                date_info.tm_wday = 5; // Saturday
            } else if (strstr(day_of_week, "sunday")) {
                date_info.tm_wday = 6; // Sunday
            }
            
            date_info.tm_mday += (7 - (date_info.tm_wday - (date_info.tm_mday % 7)) + 7) % 7;
        }
    }

    // Normalize the date structure
    mktime(&date_info);
    
    char output_date[BUFFER_SIZE];
    strftime(output_date, sizeof(output_date), "%Y-%m-%d", &date_info);
    printf("Converted date: %s\n", output_date);
}

int main() {
    char input[BUFFER_SIZE];
    
    printf("Enter date in natural language (like 'next Friday', 'today', 'tomorrow'): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character
    input[strcspn(input, "\n")] = 0;

    parse_and_convert_date(input);
    
    return 0;
}