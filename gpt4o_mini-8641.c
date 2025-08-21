//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 256
#define ASCII_HEIGHT 7
#define ASCII_WIDTH 5

// Function declarations
void init();
void draw_char(char c, int x, int y);
void clear_screen();
void print_banner();
void wait_for_keypress();

// ASCII art representations of characters A-Z and a-z
const char* ascii_art[52][ASCII_HEIGHT] = {
    {"     ###  ",
     "    #   # ",
     "   #     #",
     "   #######",
     "   #     #",
     "   #     #",
     "   #     #"},
    
    {"   ###### ",
     "   #   #  ",
     "   #   #  ",
     "   ###### ",
     "   #   #  ",
     "   #   #  ",
     "   ###### "},
    
    {"   #######",
     "   #      ",
     "   #      ",
     "   #      ",
     "   #      ",
     "   #      ",
     "   #######"},
    
    {"   #######",
     "   #      ",
     "   #      ",
     "   #  ### ",
     "   #    # ",
     "   #   ## ",
     "   #######"},
    
    {"   #######",
     "   #      ",
     "   #      ",
     "   #######",
     "   #      ",
     "   #      ",
     "   #      "},
    
    {"   #######",
     "   #      ",
     "   #      ",
     "   #######",
     "   #      ",
     "   #      ",
     "   #      "},
    
    {"     ###  ",
     "    #     ",
     "   #      ",
     "   #  ### ",
     "   #    # ",
     "   #    # ",
     "   #######"},
    
    {"     ###  ",
     "    #     ",
     "     #    ",
     "     #    ",
     "     #    ",
     "     #    ",
     "     #    "},
    
    {"   #######",
     "       #  ",
     "       #  ",
     "       #  ",
     "       #  ",
     "   ### #  ",
     "   #######"},
    
    {"   #######",
     "   #   #  ",
     "   #   #  ",
     "   #   #  ",
     "   #   #  ",
     "   #######"},
    
    {"   #######",
     "   #      ",
     "   #      ",
     "   #######",
     "   #       ",
     "   #       ",
     "   #       "},
    
    // Add more characters as needed here...
};

// Entry point of the program
int main() {
    char input[MAX_INPUT_SIZE];
    
    init(); // Initialize the program
    print_banner(); // Display a banner
    printf("Enter a string (A-Z, a-z): ");
    fgets(input, MAX_INPUT_SIZE, stdin); // Read user input

    // Clear the screen to prepare for rendering
    clear_screen();

    // Iterate through each character in the input
    for (int i = 0; input[i] != '\0'; i++) {
        char current_char = input[i];
        
        if (current_char >= 'A' && current_char <= 'Z') {
            // Draw the character in uppercase range
            draw_char(current_char, i * (ASCII_WIDTH + 1), 0);
        } else if (current_char >= 'a' && current_char <= 'z') {
            // Draw the character in lowercase range
            draw_char(current_char - 'a' + 'A', i * (ASCII_WIDTH + 1), 0);
        } else {
            // Handle unsupported characters by drawing a space
            draw_char(' ', i * (ASCII_WIDTH + 1), 0);
        }
    }

    wait_for_keypress(); // Wait for user to see output

    return 0;
}

// Function to initialize the program
void init() {
    // You can add additional initialization code here
}

// Function to draw a character at a given position
void draw_char(char c, int x, int y) {
    if (c >= 'A' && c <= 'Z') {
        int index = c - 'A';
        for (int i = 0; i < ASCII_HEIGHT; i++) {
            printf("\033[%d;%dH%s", y + i, x + 1, ascii_art[index][i]);
        }
    } else if (c >= 'a' && c <= 'z') {
        int index = c - 'a' + 26; // Lowercase letters
        for (int i = 0; i < ASCII_HEIGHT; i++) {
            printf("\033[%d;%dH%s", y + i, x + 1, ascii_art[index][i]);
        }
    } else {
        // Draw a space for unsupported characters
        for (int i = 0; i < ASCII_HEIGHT; i++) {
            printf("\033[%d;%dH%*s", y + i, x + 1, ASCII_WIDTH, " ");
        }
    }
}

// Function to clear the screen
void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape codes to clear terminal
}

// Function to print a banner
void print_banner() {
    printf("================================\n");
    printf("    Text to ASCII Art          \n");
    printf("       Version 1.0             \n");
    printf("================================\n");
}

// Function to wait for a keypress
void wait_for_keypress() {
    printf("Press enter to exit...");
    getchar();
}