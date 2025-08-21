//Falcon2-11B DATASET v1.0 Category: Color Code Converter ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// function to convert hexadecimal color code to RGB
void hexToRGB(char* hexCode, unsigned int* red, unsigned int* green, unsigned int* blue) {
    unsigned int red_val, green_val, blue_val;
    char* end_ptr;

    // check if input string is valid hexadecimal color code
    if (strlen(hexCode)!= 7) {
        fprintf(stderr, "Invalid hexadecimal color code\n");
        exit(EXIT_FAILURE);
    }

    // convert hexadecimal color code to RGB values
    red_val = strtol(hexCode, &end_ptr, 16);
    green_val = strtol(end_ptr + 1, &end_ptr, 16);
    blue_val = strtol(end_ptr + 2, &end_ptr, 16);

    // check if conversion is successful
    if (*end_ptr!= '\0') {
        fprintf(stderr, "Invalid hexadecimal color code\n");
        exit(EXIT_FAILURE);
    }

    // store RGB values
    *red = red_val;
    *green = green_val;
    *blue = blue_val;
}

// function to convert RGB values to hexadecimal color code
char* RGBToHex(unsigned int red, unsigned int green, unsigned int blue) {
    char hex_code[8];

    // convert RGB values to hexadecimal color code
    sprintf(hex_code, "#%02X%02X%02X", red, green, blue);

    return hex_code;
}

int main() {
    char hexCode[7];
    unsigned int red, green, blue;

    printf("Enter hexadecimal color code: ");
    fgets(hexCode, sizeof(hexCode), stdin);

    // remove newline character from input
    hexCode[strcspn(hexCode, "\n")] = '\0';

    // convert hexadecimal color code to RGB values
    hexToRGB(hexCode, &red, &green, &blue);

    // convert RGB values to hexadecimal color code
    printf("RGB values: %d, %d, %d\n", red, green, blue);
    printf("Hexadecimal color code: %s\n", RGBToHex(red, green, blue));

    return 0;
}