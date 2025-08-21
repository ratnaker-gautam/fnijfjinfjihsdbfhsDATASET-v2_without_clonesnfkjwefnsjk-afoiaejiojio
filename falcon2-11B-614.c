//Falcon2-11B DATASET v1.0 Category: Color Code Converter ; Style: scientific
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 6

int main() {
    char hex_code[MAX_LENGTH];
    char decimal_code[MAX_LENGTH];
    char rgb_code[MAX_LENGTH];

    printf("Enter a hex color code: ");
    fgets(hex_code, MAX_LENGTH, stdin);

    if (strlen(hex_code)!= 6) {
        printf("Invalid hex color code. Please enter a 6-digit hex code.\n");
        return 1;
    }

    for (int i = 0; i < 6; i++) {
        hex_code[i] = tolower(hex_code[i]);
    }

    char *hex_code_array = strdup(hex_code);
    char *rgb_code_array = malloc(3 * sizeof(char));

    for (int i = 0; i < 6; i++) {
        if (i == 1 || i == 2 || i == 3) {
            rgb_code_array[i - 1] = hex_code_array[i];
        } else if (i == 4 || i == 5) {
            rgb_code_array[i - 1] = hex_code_array[i - 1] + hex_code_array[i];
        } else {
            rgb_code_array[i - 1] = hex_code_array[i - 2] + hex_code_array[i - 1];
        }
    }

    int red = 0, green = 0, blue = 0;
    for (int i = 0; i < 3; i++) {
        red += rgb_code_array[i] * 16 * 16;
        green += rgb_code_array[i] * 16;
        blue += rgb_code_array[i];
    }

    decimal_code[0] = red % 256;
    decimal_code[1] = green % 256;
    decimal_code[2] = blue % 256;

    printf("RGB decimal code: %s\n", decimal_code);

    return 0;
}