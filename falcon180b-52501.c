//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void display_menu(void);
void get_input(char *input);
void convert_color_code(char *color_code, char *result);

int main(void) {
    char input[100];
    char color_code[10];
    char result[20];

    do {
        display_menu();
        get_input(input);

        if (strcmp(input, "1") == 0) {
            printf("Enter a color code (e.g. #FF0000): ");
            get_input(color_code);
            convert_color_code(color_code, result);
            printf("The color code %s in hexadecimal is %s in RGB.\n", color_code, result);
        } else if (strcmp(input, "2") == 0) {
            printf("Enter an RGB value (e.g. 255, 0, 0): ");
            get_input(input);
            convert_color_code(input, color_code);
            printf("The RGB value %s in decimal is %s in hexadecimal.\n", input, color_code);
        } else {
            printf("Invalid selection.\n");
        }

    } while (strcmp(input, "0")!= 0);

    return 0;
}

void display_menu(void) {
    printf("\n");
    printf("Romeo and Juliet Color Code Converter\n");
    printf("1. Convert hexadecimal color code to RGB\n");
    printf("2. Convert RGB value to hexadecimal color code\n");
    printf("0. Exit\n");
    printf("\n");
}

void get_input(char *input) {
    printf("Enter your selection: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';
}

void convert_color_code(char *color_code, char *result) {
    int red, green, blue;

    if (strlen(color_code)!= 7 || color_code[0]!= '#') {
        strcpy(result, "Invalid color code.");
        return;
    }

    sscanf(color_code, "#%02X%02X%02X", &red, &green, &blue);

    sprintf(result, "%d, %d, %d", red, green, blue);
}