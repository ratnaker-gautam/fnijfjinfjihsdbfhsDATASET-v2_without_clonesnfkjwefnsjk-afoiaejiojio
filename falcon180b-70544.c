//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: funny
// A Colorful Journey to the Rainbow Land

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A function to convert RGB values to hexadecimal format
void rgb_to_hex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// A function to convert hexadecimal format to RGB values
void hex_to_rgb(char* hex, int* r, int* g, int* b) {
    sscanf(hex, "#%02X%02X%02X", r, g, b);
}

// A function to print the usage of the program
void print_usage() {
    printf("Usage:./color_converter [OPTION]\n");
    printf("Options:\n");
    printf("-r <red_value> <green_value> <blue_value> : Convert RGB values to hexadecimal format\n");
    printf("-h <hexadecimal_value> : Convert hexadecimal format to RGB values\n");
}

// Main function to handle user input and call appropriate functions
int main(int argc, char** argv) {
    int r, g, b;
    char hex[7];
    if (argc < 4) {
        print_usage();
        return 1;
    }
    if (strcmp(argv[1], "-r") == 0) {
        r = atoi(argv[2]);
        g = atoi(argv[3]);
        b = atoi(argv[4]);
        rgb_to_hex(r, g, b, hex);
        printf("Hexadecimal value: %s\n", hex);
    } else if (strcmp(argv[1], "-h") == 0) {
        if (strlen(argv[2])!= 6 || argv[2][0]!= '#') {
            printf("Invalid hexadecimal value\n");
            return 1;
        }
        hex_to_rgb(argv[2], &r, &g, &b);
        printf("RGB values: %d %d %d\n", r, g, b);
    } else {
        print_usage();
        return 1;
    }
    return 0;
}

// End of the journey to the Rainbow Land