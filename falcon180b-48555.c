//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

// function to convert RGB to hex
void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

// function to convert hex to RGB
void hexToRgb(char* hex, int* r, int* g, int* b) {
    int len = strlen(hex);
    if (len!= 7) {
        *r = 0;
        *g = 0;
        *b = 0;
        return;
    }
    sscanf(hex, "#%02x%02x%02x", r, g, b);
}

// function to validate hex input
int isHex(char* hex) {
    int len = strlen(hex);
    if (len!= 7) {
        return 0;
    }
    for (int i = 0; i < len; i++) {
        if (!isxdigit(hex[i])) {
            return 0;
        }
    }
    return 1;
}

// function to validate RGB input
int isRgb(int r, int g, int b) {
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        return 0;
    }
    return 1;
}

// function to validate input
int isValid(char* input) {
    int len = strlen(input);
    if (len!= 6 && len!= 8) {
        return 0;
    }
    for (int i = 0; i < len; i++) {
        if (!isxdigit(input[i])) {
            return 0;
        }
    }
    return 1;
}

// function to convert between color codes
void convert(char* input, char* output) {
    int len = strlen(input);
    if (len == 6) {
        rgbToHex(input[0] - '0', input[1] - '0', input[2] - '0', output);
    } else if (len == 8) {
        hexToRgb(input, &input[1], &input[3], &input[5]);
        sprintf(output, "%d,%d,%d", input[1], input[3], input[5]);
    }
}

int main() {
    char input[100], output[100];
    printf("Enter a color code in either RGB or hex format:\n");
    scanf("%s", input);
    if (!isValid(input)) {
        printf("Invalid input\n");
        return 1;
    }
    convert(input, output);
    printf("Converted color code:\n%s\n", output);
    return 0;
}