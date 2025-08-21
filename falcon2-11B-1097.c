//Falcon2-11B DATASET v1.0 Category: Natural Language Date Converter ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
    char input[100];
    printf("Enter a date (YYYY-MM-DD): ");
    fgets(input, sizeof(input), stdin);

    char* month[12] = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };

    char* day[7] = {
        "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"
    };

    char* day_of_week[7] = {
        "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"
    };

    char* day_of_week_short[7] = {
        "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"
    };

    char* day_of_week_abbr[7] = {
        "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"
    };

    int month_index = 0, day_index = 0;

    for (int i = 0; i < strlen(input); i++) {
        if (!isdigit(input[i])) {
            if (input[i] == '-') {
                month_index = i + 1;
                break;
            } else if (input[i] == '/') {
                day_index = i + 1;
                break;
            }
        }
    }

    char* month_name = &input[month_index];
    char* day_name = &input[day_index];

    if (day_name[0] == '0' && day_name[1] == '0') {
        day_name++;
    }

    printf("Date: %s %s %s\n", month_name, day_name, day_of_week[day_index % 7]);

    return 0;
}