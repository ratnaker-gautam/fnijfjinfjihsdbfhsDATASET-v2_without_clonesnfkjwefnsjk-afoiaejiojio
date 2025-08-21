//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB color code to hexadecimal
void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert hexadecimal color code to RGB
void hexToRgb(char* hex, int* r, int* g, int* b) {
    if (strlen(hex)!= 7 || hex[0]!= '#') {
        *r = 0;
        *g = 0;
        *b = 0;
        return;
    }
    sscanf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to validate hexadecimal color code
int isHex(char* hex) {
    int i;
    for (i = 0; i < strlen(hex); i++) {
        if (!isxdigit(hex[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to validate RGB color code
int isRgb(char* rgb) {
    int i;
    int commaCount = 0;
    for (i = 0; i < strlen(rgb); i++) {
        if (rgb[i] == ',') {
            commaCount++;
        } else if (!isdigit(rgb[i])) {
            return 0;
        }
    }
    return (commaCount == 2 && strlen(rgb) == 9);
}

// Function to validate color code
int isValidColor(char* color) {
    if (strlen(color) == 7 && color[0] == '#') {
        return isHex(color);
    } else if (strlen(color) == 9 && color[0] == 'R' && color[1] == 'G' && color[2] == 'B' && color[3] == '(') {
        return isRgb(color);
    }
    return 0;
}

// Function to convert color code
void convertColor(char* input, char* output) {
    if (isValidColor(input)) {
        if (input[0] == '#') {
            rgbToHex(0, 0, 0, output);
        } else {
            hexToRgb(input, &output[1], &output[3], &output[5]);
            output[0] = '#';
        }
    } else {
        strcpy(output, "Invalid Color Code");
    }
}

int main() {
    char input[100], output[100];

    // Prompt user for input
    printf("Enter a color code: ");
    scanf("%s", input);

    // Convert color code
    convertColor(input, output);

    // Display output
    printf("The %s color code is: %s\n", input, output);

    return 0;
}