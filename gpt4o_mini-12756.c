//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void display_intro() {
    printf("Welcome to the Enigmatic Hexadecimal Converter!\n");
    printf("Featuring avant-garde transformation from decimal to hexadecimal!\n");
    printf("===============================================\n");
}

void convert_to_hexadecimal(int decimal, char *hexadecimal) {
    int temp;
    char hex_digits[] = "0123456789ABCDEF";
    int index = 0;
    
    if (decimal == 0) {
        strcpy(hexadecimal, "0");
        return;
    }
    
    while (decimal != 0) {
        temp = decimal % 16;
        hexadecimal[index++] = hex_digits[temp];
        decimal = decimal / 16;
    }

    hexadecimal[index] = '\0';
    
    // Reverse to get the correct order
    for (int i = 0; i < index / 2; i++) {
        char t = hexadecimal[i];
        hexadecimal[i] = hexadecimal[index - i - 1];
        hexadecimal[index - i - 1] = t;
    }
}

void display_result(int decimal, const char *hexadecimal) {
    printf("===============================================\n");
    printf("Decimal: %d\n", decimal);
    printf("Hexadecimal: %s\n", hexadecimal);
    printf("===============================================\n");
}

int main() {
    display_intro();

    char input[20];
    int decimal;
    char hexadecimal[20];

    while (1) {
        printf("Enter a positive decimal number (or 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);

        // Check if the user wants to exit
        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting the Enigmatic Hexadecimal Converter. Farewell!\n");
            break;
        }

        // Validate the input
        decimal = atoi(input);
        if (decimal < 0) {
            printf("Hmm, a negative number? That's puzzling! Try again with a positive number.\n");
            continue;
        }

        convert_to_hexadecimal(decimal, hexadecimal);
        display_result(decimal, hexadecimal);
    }

    return 0;  // The end of this mystical quest
}