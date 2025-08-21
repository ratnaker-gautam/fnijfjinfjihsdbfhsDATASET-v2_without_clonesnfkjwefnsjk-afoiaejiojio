//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void convertDateToUnix(const char *dateStr) {
    struct tm tm;
    char *result;

    // Parse the date string. Expecting the format "DD-MM-YYYY"
    if (strptime(dateStr, "%d-%m-%Y", &tm) == NULL) {
        printf("Error: Unable to parse date format. Use 'DD-MM-YYYY'.\n");
        return;
    }

    // Normalize tm structure
    tm.tm_isdst = -1; // Not considering Daylight Saving Time

    // Get the Unix timestamp
    time_t unixTime = timegm(&tm);
    if (unixTime == -1) {
        printf("Error: Unable to convert to Unix time.\n");
        return;
    }

    printf("The date %s corresponds to Unix time: %ld\n", dateStr, (long)unixTime);
}

void convertUnixToDate(long unixTime) {
    struct tm *tm;

    // Convert Unix timestamp to struct tm
    tm = gmtime(&unixTime);
    if (tm == NULL) {
        printf("Error: Unable to convert Unix time to date.\n");
        return;
    }

    // Create a formatted date string
    char dateStr[11];
    strftime(dateStr, sizeof(dateStr), "%d-%m-%Y", tm);
    printf("The Unix time %ld corresponds to the date: %s\n", unixTime, dateStr);
}

int main() {
    char input[50];
    int choice;

    printf("🚀 Welcome to the Cosmic Date Converter! 🌌\n");
    printf("Choose an option:\n");
    printf("1. Convert date 'DD-MM-YYYY' to Unix Timestamp\n");
    printf("2. Convert Unix Timestamp to date 'DD-MM-YYYY'\n");
    printf("3. Exit\n");

    while (1) {
        printf("\nEnter your choice: ");
        fgets(input, sizeof(input), stdin);
        choice = atoi(input);

        switch (choice) {
            case 1: {
                char dateStr[11];
                printf("Enter date (DD-MM-YYYY): ");
                fgets(dateStr, sizeof(dateStr), stdin);
                dateStr[strcspn(dateStr, "\n")] = 0; // Remove newline character
                convertDateToUnix(dateStr);
                break;
            }
            case 2: {
                printf("Enter Unix timestamp: ");
                fgets(input, sizeof(input), stdin);
                long unixTime = atol(input);
                convertUnixToDate(unixTime);
                break;
            }
            case 3:
                printf("Farewell, cosmic traveler! 🌠\n");
                exit(0);
            default:
                printf("Please enter a valid choice 😊.\n");
        }
    }
}