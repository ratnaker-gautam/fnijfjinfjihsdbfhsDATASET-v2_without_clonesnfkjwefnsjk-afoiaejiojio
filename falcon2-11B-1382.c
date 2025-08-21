//Falcon2-11B DATASET v1.0 Category: Natural Language Date Converter ; Style: energetic
#include <stdio.h>
#include <string.h>

// Function to convert date from natural language format to MM/DD/YYYY
void convertDate(char *date) {
    char *token = strtok(date, " "); // Get the first token of the date string
    char *month = strtok(NULL, " "); // Get the month of the date string
    char *day = strtok(NULL, " "); // Get the day of the date string
    char *year = strtok(NULL, " "); // Get the year of the date string

    // Check if the token is valid
    if (token!= NULL && month!= NULL && day!= NULL && year!= NULL) {
        int monthNum = 0;
        int dayNum = 0;
        int yearNum = 0;

        if (strcmp(month, "January") == 0) {
            monthNum = 1;
        } else if (strcmp(month, "February") == 0) {
            monthNum = 2;
        } else if (strcmp(month, "March") == 0) {
            monthNum = 3;
        } else if (strcmp(month, "April") == 0) {
            monthNum = 4;
        } else if (strcmp(month, "May") == 0) {
            monthNum = 5;
        } else if (strcmp(month, "June") == 0) {
            monthNum = 6;
        } else if (strcmp(month, "July") == 0) {
            monthNum = 7;
        } else if (strcmp(month, "August") == 0) {
            monthNum = 8;
        } else if (strcmp(month, "September") == 0) {
            monthNum = 9;
        } else if (strcmp(month, "October") == 0) {
            monthNum = 10;
        } else if (strcmp(month, "November") == 0) {
            monthNum = 11;
        } else if (strcmp(month, "December") == 0) {
            monthNum = 12;
        }

        // Convert month name to number
        if (monthNum!= 0) {
            int monthLen = strlen(month);
            char monthNumStr[monthLen + 1];
            strcpy(monthNumStr, month);
            monthNumStr[monthLen] = '\0';

            int monthNumber = atoi(monthNumStr);
            if (monthNumber == 0) {
                monthNumber = 1;
            } else if (monthNumber > 12) {
                monthNumber = 1;
            }

            strcpy(month, monthNumStr);
            monthNum = monthNumber;
        }

        // Convert day name to number
        if (day!= NULL) {
            int dayLen = strlen(day);
            char dayNumStr[dayLen + 1];
            strcpy(dayNumStr, day);
            dayNumStr[dayLen] = '\0';

            int dayNumber = atoi(dayNumStr);
            if (dayNumber == 0) {
                dayNumber = 1;
            } else if (dayNumber > 31) {
                dayNumber = 1;
            }

            strcpy(day, dayNumStr);
            dayNum = dayNumber;
        }

        // Convert year name to number
        if (year!= NULL) {
            int yearLen = strlen(year);
            char yearNumStr[yearLen + 1];
            strcpy(yearNumStr, year);
            yearNumStr[yearLen] = '\0';

            int yearNumber = atoi(yearNumStr);
            if (yearNumber == 0) {
                yearNumber = 1;
            } else if (yearNumber > 99) {
                yearNumber = 1;
            }

            strcpy(year, yearNumStr);
            yearNum = yearNumber;
        }

        // Convert month, day, and year to MM/DD/YYYY format
        char formattedDate[20];
        sprintf(formattedDate, "%02d/%02d/%04d", monthNum, dayNum, yearNum);
        printf("%s\n", formattedDate);
    }
}

int main() {
    char date[100];
    printf("Enter a date in natural language format: ");
    fgets(date, sizeof(date), stdin);

    convertDate(date);

    return 0;
}