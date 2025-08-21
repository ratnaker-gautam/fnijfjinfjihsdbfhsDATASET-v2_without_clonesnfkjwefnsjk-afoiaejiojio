//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 20

// Function to generate ASCII representation of characters
void generate_ascii_art(char *input) {
    // A simple mapping of characters to ASCII art representations
    const char *ascii_art[128] = {
        ['A'] = "  __  \n /__\\ \n/    \\\n",
        ['B'] = " ____ \n| __ )\n|  _ \\\n|_| \\_\\\n",
        ['C'] = "  ___ \n / __|\n| (__ \n \\___|\n",
        ['D'] = " ____ \n|  _ \\ \n| | | |\n|_| |_|\n",
        ['E'] = " _____ \n| ____|\n|  _|  \n|_|    \n",
        ['F'] = " _____ \n|  ___|\n| |_   \n|  _|  \n|_|    \n",
        ['G'] = "  __ _ \n / _` |\n| (_| |\n \\__,_|\n",
        ['H'] = " _   _ \n| | | |\n| |_| |\n|_____|",
        ['I'] = " ___ \n|_ _|\n | | \n|___|\n",
        ['J'] = "     _ \n    | |\n _  | |\n(_) |_|\n",
        ['K'] = " _  __\n| |/ /\n| ' < \n|_|\_\\\n",
        ['L'] = " _     \n| |    \n| |___ \n|_____|\n",
        ['M'] = " _    _ \n| |  | |\n| |  | |\n|_|__|_|\n",
        ['N'] = " _   _ \n| \\ | |\n|  \\| |\n|_|\\__|\n",
        ['O'] = "  ___  \n / _ \\ \n| | | |\n \\___/ \n",
        ['P'] = " ____  \n|  _ \\ \n| |_) |\n|____/ \n",
        ['Q'] = "  ___  \n / _ \\ \n| (_) |\n \\___| \n",
        ['R'] = " ____  \n|  _ \\ \n| |_) |\n|____/ \n",
        ['S'] = "  ____ \n / ___|\n \\___ \\\n  ___) |\n |____/ \n",
        ['T'] = " _____ \n|_   _|\n  | |  \n  |_|  \n",
        ['U'] = "_    _ \n| |  | |\n| |  | |\n|_|  |_|\n",
        ['V'] = "_    _ \n| |  | |\n| |  | |\n \\__/  \n",
        ['W'] = "_    _ \n| |  | |\n| |  | |\n|_|  |_|\n",
        ['X'] = "_  __  _\n \\ \\/ / \n  >  <  \n /_/\\_\\ \n",
        ['Y'] = "_    _ \n| |  | |\n| |  | |\n \\__/  \n",
        ['Z'] = " _____ \n|__   |\n  | |  \n  |_|  \n",
        // Add more characters as needed
    };

    // Output each character's ASCII art
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] >= 0 && input[i] < 128) {
            if (ascii_art[input[i]] != NULL) {
                printf("%s", ascii_art[input[i]]);
            } else {
                printf("%c\n", input[i]); // Print regular character if no art
            }
        }
    }
}

int main() {
    char input[200];
    
    // Shape shifting title
    printf("Welcome to the Shape Shifting ASCII Art Generator!\n");
    printf("Type your message (max 200 characters): ");
    
    // Get user input
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }
    
    // Remove the newline character from fgets
    input[strcspn(input, "\n")] = 0;

    printf("\nGenerating ASCII art for: %s\n", input);
    generate_ascii_art(input);
    
    return EXIT_SUCCESS;
}