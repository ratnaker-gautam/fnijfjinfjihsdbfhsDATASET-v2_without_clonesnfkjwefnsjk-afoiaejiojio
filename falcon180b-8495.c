//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEMP 1000
#define MIN_TEMP -1000

int main() {
    char temp_str[20];
    int temp;
    int count = 0;
    int max_temp = MIN_TEMP;
    int min_temp = MAX_TEMP;

    // Loop until user enters valid input
    while (1) {
        printf("Enter temperature in Celsius (between %d and %d): ", MIN_TEMP, MAX_TEMP);
        fgets(temp_str, sizeof(temp_str), stdin);

        // Check if input is valid
        if (temp_str[0] == '\n') {
            printf("Invalid input. Please try again.\n");
            continue;
        }

        // Convert input to integer
        for (int i = 0; i < strlen(temp_str); i++) {
            if (!isdigit(temp_str[i])) {
                printf("Invalid input. Please try again.\n");
                break;
            }
        }

        // Check if input is within valid range
        temp = atoi(temp_str);
        if (temp < MIN_TEMP || temp > MAX_TEMP) {
            printf("Temperature must be between %d and %d.\n", MIN_TEMP, MAX_TEMP);
            continue;
        }

        // Update max and min temperature
        if (temp > max_temp) {
            max_temp = temp;
        }
        if (temp < min_temp) {
            min_temp = temp;
        }

        // Count number of valid inputs
        count++;

        // Exit loop if user enters valid input 10 times in a row
        if (count == 10) {
            break;
        }
    }

    // Print summary of temperature readings
    printf("Number of valid inputs: %d\n", count);
    printf("Maximum temperature: %d\n", max_temp);
    printf("Minimum temperature: %d\n", min_temp);

    return 0;
}