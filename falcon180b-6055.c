//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CODE_LENGTH 7

typedef struct {
    char *name;
    int value;
} ColorCode;

ColorCode color_codes[] = {
    {"black", 0},
    {"maroon", 1},
    {"green", 2},
    {"olive", 3},
    {"navy", 4},
    {"purple", 5},
    {"teal", 6},
    {"silver", 7},
    {"gray", 8},
    {"red", 9},
    {"lime", 10},
    {"yellow", 11},
    {"blue", 12},
    {"fuchsia", 13},
    {"aqua", 14},
    {"white", 15}
};

int num_color_codes = sizeof(color_codes) / sizeof(ColorCode);

int main() {
    char input_string[100];
    int i, j, k;

    printf("Welcome to the futuristic C Color Code Converter!\n");
    printf("Enter a color code (e.g. #FF0000 for red): ");
    fgets(input_string, sizeof(input_string), stdin);

    if (input_string[0]!= '#') {
        printf("Invalid input. Please enter a color code starting with #.\n");
        return 1;
    }

    input_string[strcspn(input_string, "\n")] = '\0'; // Remove newline character

    for (i = 0; i < strlen(input_string); i++) {
        if (!isxdigit(input_string[i])) {
            printf("Invalid input. Please enter a valid hexadecimal color code.\n");
            return 1;
        }
    }

    int red = 0, green = 0, blue = 0;

    if (strlen(input_string) == 7) {
        red = (int)strtol(input_string + 1, NULL, 16);
        green = (int)strtol(input_string + 3, NULL, 16);
        blue = (int)strtol(input_string + 5, NULL, 16);
    } else if (strlen(input_string) == 4) {
        red = (int)strtol(input_string + 1, NULL, 16) * 16;
        green = (int)strtol(input_string + 1, NULL, 16) * 16;
        blue = (int)strtol(input_string + 1, NULL, 16) * 16;
    } else {
        printf("Invalid input. Please enter a valid hexadecimal color code.\n");
        return 1;
    }

    int closest_match = 0;
    int min_difference = 1000;

    for (i = 0; i < num_color_codes; i++) {
        int curr_difference = abs(red - color_codes[i].value) + abs(green - color_codes[i].value) + abs(blue - color_codes[i].value);

        if (curr_difference < min_difference) {
            min_difference = curr_difference;
            closest_match = color_codes[i].value;
        }
    }

    printf("The closest match for the color code %s is %s (#%06X).\n", input_string, color_codes[closest_match].name, closest_match);

    return 0;
}