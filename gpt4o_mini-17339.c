//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT 100

void trim_newline(char *str) {
    str[strcspn(str, "\n")] = 0; // Removes newline character
}

// Function to parse and convert natural date input
void parse_input(char *input) {
    time_t now;
    struct tm *tm_now;
    char output[100];

    // Get current time
    time(&now);
    tm_now = localtime(&now);

    if (strstr(input, "today")) {
        strftime(output, sizeof(output), "Today is: %Y-%m-%d", tm_now);
    } else if (strstr(input, "tomorrow")) {
        tm_now->tm_mday += 1;
        mktime(tm_now); // Normalize the date
        strftime(output, sizeof(output), "Tomorrow is: %Y-%m-%d", tm_now);
    } else if (strstr(input, "yesterday")) {
        tm_now->tm_mday -= 1;
        mktime(tm_now); // Normalize the date
        strftime(output, sizeof(output), "Yesterday was: %Y-%m-%d", tm_now);
    } else if (strstr(input, "next")) {
        char *day = strtok(input, " ");
        day = strtok(NULL, " "); // Skip 'next'
        if (day) {
            // Calculate the next occurrence of the specified day
            char *days_of_week[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
            int current_day = tm_now->tm_wday;
            for (int i = 0; i < 7; i++) {
                if (strcasecmp(day, days_of_week[i]) == 0) {
                    // Set the date to next occurrence
                    tm_now->tm_mday += (i - current_day + 7) % 7 + 7; // next week
                    break;
                }
            }
            mktime(tm_now); // Normalize the date
            strftime(output, sizeof(output), "Next %s is: %Y-%m-%d", tm_now->tm_wday == 0 ? "Sunday" : day);
        } else {
            strcpy(output, "Invalid input! Please specify a day after 'next'.");
        }
    } else if (strstr(input, "from today")) {
        char *token = strtok(input, " ");
        int days = -1;
        while (token != NULL) {
            if (strcmp(token, "from") == 0) {
                token = strtok(NULL, " ");
                if (strcmp(token, "today") == 0) {
                    // All that’s left is to add days.
                    token = strtok(NULL, " ");
                    if (token && sscanf(token, "%d", &days) == 1) {
                        tm_now->tm_mday += days;
                        mktime(tm_now); // Normalize the date
                        strftime(output, sizeof(output), "In %d days, the date will be: %Y-%m-%d", tm_now);
                    } else {
                        strcpy(output, "Invalid input! Please specify a valid number of days.");
                    }
                }
            }
            token = strtok(NULL, " ");
        }
    } else {
        strcpy(output, "Sorry, I didn't understand that! Please try again.");
    }

    printf("%s\n", output);
}

int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Natural Language Date Converter!\n");
    printf("You can enter dates like 'today', 'tomorrow', 'next Friday', or '2 weeks from today'.\n");
    printf("Type 'exit' to leave the program.\n");

    while (1) {
        printf("Please enter a date: ");
        fgets(input, sizeof(input), stdin);
        trim_newline(input);

        if (strcasecmp(input, "exit") == 0) {
            break;
        }

        parse_input(input);
        printf("\n");
    }

    printf("Thank you for using the date converter! Until next time!\n");
    return 0;
}