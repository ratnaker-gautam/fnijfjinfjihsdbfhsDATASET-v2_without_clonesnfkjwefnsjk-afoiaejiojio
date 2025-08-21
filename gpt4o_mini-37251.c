//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_TEXT_LENGTH 100
#define MAX_ASCII_LENGTH 1000

void print_ascii_art(char *text) {
    char *ascii_art[] = {
        "  _              _             _           ",
        " | |            | |           | |          ",
        " | |__   ___   | | ___  _ __ | | ___ _ __  ",
        " | '_ \\ / _ \\  | |/ _ \\| '_ \\| |/ _ \\ '__| ",
        " | | | | (_) | | | (_) | | | | |  __/ |     ",
        " |_| |_|\\___/  |_|\\___/|_| |_|_|\\___|_|     ",
    };
    
    int art_height = sizeof(ascii_art) / sizeof(ascii_art[0]);
    
    for (int i = 0; i < art_height; i++) {
        for (int j = 0; j < strlen(text); j++) {
            if (text[j] >= 'A' && text[j] <= 'Z') {
                // Assuming each letter corresponds to its ASCII art representation
                printf("%c", text[j]);
            } else if (text[j] >= 'a' && text[j] <= 'z') {
                // Transform to uppercase for ASCII art representation
                printf("%c", text[j] - ('a' - 'A'));
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void clear_screen() {
    // Clear the console (Linux command)
    printf("\033[H\033[J");
}

void center_text(char *text) {
    int length = strlen(text);
    int space = (MAX_TEXT_LENGTH - length) / 2;
    for (int i = 0; i < space; i++) {
        printf(" ");
    }
    printf("%s\n", text);
}

void print_art_with_effects(char *text) {
    for (int i = 0; i < strlen(text); i++) {
        if (text[i] == ' ') {
            putchar(' ');
            usleep(200000); // Delay for effect
            continue;
        }
        putchar(text[i]);
        fflush(stdout);
        usleep(200000); // Delay for effect
    }
    printf("\n");
}

void get_input(char *input) {
    printf("Enter text to convert to ASCII art (max %d characters): ", MAX_TEXT_LENGTH - 1);
    fgets(input, MAX_TEXT_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character if exists
}

int main() {
    char text[MAX_TEXT_LENGTH];

    clear_screen();
    printf("Welcome to the C Text to ASCII Art Generator!\n");
    
    while (1) {
        get_input(text);
        
        // Check for exit command
        if (strcmp(text, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        clear_screen();

        printf("Displaying ASCII art for: ");
        print_art_with_effects(text);
        printf("\n");
        print_ascii_art(text);
    }

    return 0;
}