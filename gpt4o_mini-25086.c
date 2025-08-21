//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 100

void printIntroduction() {
    printf("Welcome to the Color Code Converter!\n");
    printf("In this program, you shall convert color names to their respective RGB values\n");
    printf("and vice versa, with an air of intrigue befitting the great detective himself.\n\n");
}

void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

void hexToRgb(const char* hex, int* r, int* g, int* b) {
    sscanf(hex + 1, "%02X%02X%02X", r, g, b);
}

void printColorInfo(const char* colorName) {
    if (strcmp(colorName, "Red") == 0) {
        printf("Red: RGB(255, 0, 0)\n");
    } else if (strcmp(colorName, "Green") == 0) {
        printf("Green: RGB(0, 255, 0)\n");
    } else if (strcmp(colorName, "Blue") == 0) {
        printf("Blue: RGB(0, 0, 255)\n");
    } else if (strcmp(colorName, "White") == 0) {
        printf("White: RGB(255, 255, 255)\n");
    } else if (strcmp(colorName, "Black") == 0) {
        printf("Black: RGB(0, 0, 0)\n");
    } else {
        printf("Alas! That color is unknown to me.\n");
    }
}

void addColorToHistory(const char* color, const char* conversionType) {
    FILE *file = fopen("color_history.txt", "a");
    if (file != NULL) {
        fprintf(file, "%s: %s\n", color, conversionType);
        fclose(file);
    } else {
        printf("Could not access the history file to record the conversion.\n");
    }
}

void viewConversionHistory() {
    char line[MAX_INPUT_SIZE];
    FILE *file = fopen("color_history.txt", "r");
    if (file == NULL) {
        printf("Could not access the history file.\n");
        return;
    }
    
    printf("--- Conversion History ---\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
    printf("--------------------------\n");
}

int main() {
    char command[MAX_INPUT_SIZE];
    char hex[8];
    int r, g, b;

    printIntroduction();

    while (1) {
        printf("Please enter your command (convert, history, exit): ");
        fgets(command, MAX_INPUT_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "convert") == 0) {
            char input[MAX_INPUT_SIZE];
            printf("Enter 'RGB' for RGB to Hex conversion or 'Hex' for Hex to RGB conversion: ");
            fgets(input, MAX_INPUT_SIZE, stdin);
            input[strcspn(input, "\n")] = 0; // Remove newline character

            if (strcmp(input, "RGB") == 0) {
                printf("Enter RGB values separated by spaces: ");
                scanf("%d %d %d", &r, &g, &b);
                getchar(); // Consume newline character left by scanf

                rgbToHex(r, g, b, hex);
                printf("Hexadecimal value: %s\n", hex);
                addColorToHistory(hex, "RGB to Hex");
                
            } else if (strcmp(input, "Hex") == 0) {
                printf("Enter Hex value (e.g., #FFFFFF): ");
                scanf("%s", hex);
                getchar(); // Consume newline character left by scanf

                hexToRgb(hex, &r, &g, &b);
                printf("RGB values: (%d, %d, %d)\n", r, g, b);
                addColorToHistory(hex, "Hex to RGB");
                
            } else {
                printf("Invalid option. Please try again.\n");
            }
        } else if (strcmp(command, "history") == 0) {
            viewConversionHistory();
        } else if (strcmp(command, "exit") == 0) {
            printf("Leaving the world of color behind. Until next time!\n");
            break;
        } else {
            printf("Unfathomable command! Please try again.\n");
        }
    }

    return 0;
}