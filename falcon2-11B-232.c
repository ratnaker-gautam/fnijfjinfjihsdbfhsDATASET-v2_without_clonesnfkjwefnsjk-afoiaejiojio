//Falcon2-11B DATASET v1.0 Category: Natural Language Date Converter ; Style: cheerful
#include <stdio.h>
#include <ctype.h>

// Function to convert natural language date to numerical equivalent
int natural_to_numerical(char* date) {
    int month = -1;
    int day = -1;
    int year = -1;

    // Convert month to integer
    for (int i = 0; i < 12; i++) {
        if (tolower(date[i]) == 'j') {
            month = i;
            break;
        }
    }

    // Convert day to integer
    for (int i = 0; i < 31; i++) {
        if (tolower(date[i]) == 't') {
            day = i;
            break;
        }
    }

    // Convert year to integer
    for (int i = 0; i < 4; i++) {
        if (tolower(date[i]) == 't') {
            year = i;
            break;
        }
    }

    if (month == -1 || day == -1 || year == -1) {
        return -1; // Invalid date format
    }

    return (month * 100 + day) * 10000 + year;
}

// Function to print the converted numerical date
void print_numerical_date(int numerical_date) {
    int month = (numerical_date / 10000) % 100;
    int day = (numerical_date / 100) % 100;
    int year = numerical_date % 100;

    printf("%d-%d-%d\n", year, month, day);
}

int main() {
    char date[100];
    printf("Enter a natural language date (e.g. January 15, 2022): ");
    fgets(date, 100, stdin);

    // Remove trailing newline character
    date[strcspn(date, "\n")] = '\0';

    // Convert date to numerical equivalent
    int numerical_date = natural_to_numerical(date);

    if (numerical_date!= -1) {
        printf("Numerical date: %d\n", numerical_date);
        print_numerical_date(numerical_date);
    }

    return 0;
}