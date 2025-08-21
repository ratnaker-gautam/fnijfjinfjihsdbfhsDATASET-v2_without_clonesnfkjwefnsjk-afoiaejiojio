//Falcon2-11B DATASET v1.0 Category: Natural Language Date Converter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LEN 50

int main()
{
    char input[MAX_LEN], output[MAX_LEN];
    int len, i, j, year, month, day, dow, dow_text;

    // Read the input date from the user
    printf("Enter the date in natural language (e.g. January 15, 2022): ");
    fgets(input, MAX_LEN, stdin);

    // Convert the input date to a numerical format
    len = strlen(input);
    for (i = 0; i < len; i++) {
        if (isdigit(input[i])) {
            break;
        }
    }
    if (i == len) {
        printf("Invalid date format\n");
        return 0;
    }

    year = atoi(&input[i]);
    i += 4;
    month = atoi(&input[i]);
    i += 3;
    day = atoi(&input[i]);

    // Convert the numerical date to the natural language format
    dow_text = "Monday";
    if (day > 1 && day <= 7) {
        dow = day - 1;
        dow_text = "Sunday";
        for (j = 7; j > dow; j--) {
            dow_text = "Saturday";
        }
    } else if (day > 7 && day <= 13) {
        dow = day - 8;
        for (j = 13; j > dow; j--) {
            dow_text = "Saturday";
        }
    } else if (day > 13 && day <= 19) {
        dow = day - 14;
        for (j = 19; j > dow; j--) {
            dow_text = "Saturday";
        }
    } else if (day > 19 && day <= 25) {
        dow = day - 20;
        for (j = 25; j > dow; j--) {
            dow_text = "Saturday";
        }
    } else if (day > 25 && day <= 31) {
        dow = day - 26;
        for (j = 31; j > dow; j--) {
            dow_text = "Saturday";
        }
    }

    // Construct the output date in natural language format
    sprintf(output, "%s %d, %d", dow_text, month, year);

    // Print the output date
    printf("Output date in natural language format: %s\n", output);

    return 0;
}