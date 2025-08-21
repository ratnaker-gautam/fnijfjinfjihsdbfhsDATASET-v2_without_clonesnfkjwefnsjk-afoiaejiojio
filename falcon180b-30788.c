//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: realistic
#include <stdio.h>
#include <string.h>

//Function to convert RGB color code to hexadecimal format
char* rgbToHex(int r, int g, int b) {
    char hex[7] = {0};
    sprintf(hex, "#%02X%02X%02X", r, g, b);
    return strdup(hex);
}

//Function to convert hexadecimal color code to RGB format
void hexToRgb(char* hex, int* r, int* g, int* b) {
    if (strlen(hex)!= 7 || hex[0]!= '#') {
        printf("Invalid hexadecimal color code\n");
        return;
    }
    sscanf(hex + 1, "%02X%02X%02X", r, g, b);
}

//Function to validate color code input
int isValidColorCode(char* colorCode) {
    int length = strlen(colorCode);
    if (length == 7 && colorCode[0] == '#') {
        for (int i = 1; i < length; i++) {
            if (!isxdigit(colorCode[i])) {
                return 0;
            }
        }
        return 1;
    } else if (length == 9 && colorCode[0] == 'R' && colorCode[1] == 'G' && colorCode[2] == 'B') {
        for (int i = 3; i < length; i++) {
            if (!isdigit(colorCode[i])) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

//Function to print usage instructions
void printUsage() {
    printf("Usage:./colorConverter <colorCode> <outputFormat>\n");
    printf("Color code formats: #RRGGBB or RRGGBB\n");
    printf("Output formats: hex or rgb\n");
}

int main(int argc, char* argv[]) {
    if (argc!= 4) {
        printUsage();
        return 1;
    }

    char* colorCode = argv[1];
    char* outputFormat = argv[3];

    if (!isValidColorCode(colorCode)) {
        printf("Invalid color code\n");
        return 1;
    }

    int r, g, b;
    hexToRgb(colorCode, &r, &g, &b);

    if (strcmp(outputFormat, "hex") == 0) {
        printf("%s\n", rgbToHex(r, g, b));
    } else if (strcmp(outputFormat, "rgb") == 0) {
        printf("RGB: %d %d %d\n", r, g, b);
    } else {
        printf("Invalid output format\n");
        return 1;
    }

    return 0;
}