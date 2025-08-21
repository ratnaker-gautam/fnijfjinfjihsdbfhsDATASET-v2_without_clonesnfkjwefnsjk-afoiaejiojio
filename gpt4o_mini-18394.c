//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_INPUT_LENGTH 256
#define FIGLET_PATH "/usr/bin/figlet" // Path to the figlet binary

void display_ascii_art(char *text) {
    char command[MAX_INPUT_LENGTH + 50];
    snprintf(command, sizeof(command), "%s -f slant \"%s\"", FIGLET_PATH, text);
    
    // Execute the command to generate ASCII art using figlet
    system(command);
}

void print_banner() {
    printf("\033[1;34m"); // Blue color
    printf("====================================\n");
    printf("      C Text to ASCII Art Generator\n");
    printf("               By OpenAI\n");
    printf("====================================\n");
    printf("\033[0m"); // Reset color
}

int main() {
    print_banner();

    char input[MAX_INPUT_LENGTH];
    
    // Get user input
    printf("Enter text to convert to ASCII art (max %d characters): ", MAX_INPUT_LENGTH - 1);
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;
        
        // Check if the input is empty
        if (strlen(input) == 0) {
            printf("\033[1;31mError: No input provided!\033[0m\n", input);
            return 1;
        }

        // Display the ASCII art
        printf("\nYour ASCII Art:\n");
        display_ascii_art(input);
    } else {
        printf("\033[1;31mError: Unable to read input!\033[0m\n");
        return 1;
    }

    printf("\nThank you for using the C Text to ASCII Art Generator!\n");
    printf("====================================\n");
    return 0;
}