//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100
#define ASCII_MAX 127

// Function prototypes
void initialize_ascii_map(char ascii_map[ASCII_MAX][10]);
void print_ascii_art(const char ascii_map[ASCII_MAX][10], char *input);
void clear_screen();

int main() {
    char ascii_map[ASCII_MAX][10];
    char input[MAX_INPUT_LENGTH];

    // Initialize the ASCII art map
    initialize_ascii_map(ascii_map);

    // Clear the screen
    clear_screen();

    printf("************ ASCII Art Generator ************\n");
    printf("Enter a string (max %d characters), or 'exit' to quit: \n", MAX_INPUT_LENGTH - 1);

    while (1) {
        // Get user input
        printf("> ");
        fgets(input, MAX_INPUT_LENGTH, stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Print the ASCII art
        print_ascii_art(ascii_map, input);
    }

    printf("Thank you for using the ASCII art generator!\n");
    return 0;
}

// Function to initialize ASCII art map
void initialize_ascii_map(char ascii_map[ASCII_MAX][10]) {
    // Populate the map for simplicity. 
    // Each character will generate a simple representation here.
    for (int i = 0; i < ASCII_MAX; i++) {
        sprintf(ascii_map[i], "[%c]", i); // Simple representation
    }

    // Adding more complex representations (simple for the example)
    strcpy(ascii_map['A'], "  /\  \n /  \ \n/____\\ \n|    | \n|    | ");
    strcpy(ascii_map['B'], "|--- \ \n|    | \n|---  \n|    | \n|___| ");
    strcpy(ascii_map['C'], "  ____ \n / ___|\n| |    \n| |___ \n \\____|");
    // Add more characters as desired ...
}

// Function to print ASCII art representation of the input string
void print_ascii_art(const char ascii_map[ASCII_MAX][10], char *input) {
    printf("ASCII Art Representation:\n");

    for (size_t i = 0; i < strlen(input); i++) {
        char ch = input[i];
        if (ch >= ' ' && ch < ASCII_MAX) {
            printf("%s\n", ascii_map[(int)ch]);
        } else {
            printf("[%c] Not Supported!\n", ch); // Unsupported characters
        }
    }
}

// Function to clear the console
void clear_screen() {
    // This function attempts to clear the terminal screen.
    // The command is based on UNIX-like systems.
    const char *clear_screen_cmd = "clear";
    system(clear_screen_cmd);
}