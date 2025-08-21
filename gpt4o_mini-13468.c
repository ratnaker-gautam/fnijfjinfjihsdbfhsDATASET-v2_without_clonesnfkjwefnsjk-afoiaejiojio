//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ASCII_ART_HEIGHT 10
#define ASCII_ART_WIDTH 80

// Function to create a basic ASCII art representation of the input text
void textToASCII(const char *text, char asciiArt[MAX_ASCII_ART_HEIGHT][ASCII_ART_WIDTH]) {
    int i, j;
    char *font[] = {
        "  #  #   #                      # # #  #            # # # ",
        "  #  #  # #                    #    # #            #      ",
        "  #  # #   #                 #     #   #       #   #      ",
        "  ####       #   #         # # # #     #      #####      ",
        "  #  #       #   #         ##    #     #     #   #      ",
        "  #  #      #     #         #   #      #       #  #      ",
        "  #  #      #     #         #   #       #      #   #     ",
        "  #  #       #   #          #   #       #      #   #     ",
        "  #  #       #   #          #   #       #      #   #      ",
        "  #  #       #   #          #   #       #      #   #      ",
    };

    for(i = 0; i < MAX_ASCII_ART_HEIGHT; i++) {
        for(j = 0; j < strlen(text); j++) {
            if(text[j] >= 'A' && text[j] <= 'Z') {
                // Convert character 'A' to 'Z' to the corresponding ASCII art representation
                asciiArt[i][j * 7] = font[i][0];  // # for the first character
                for(int k = 1; k < 7; k++) {
                    asciiArt[i][j * 7 + k] = font[i][k]; // Fill the rest
                }
            } else {
                // Fill with spaces if not an A-Z character
                asciiArt[i][j * 7] = ' ';
                for(int k = 1; k < 7; k++) {
                    asciiArt[i][j * 7 + k] = ' '; // Fill the rest with spaces
                }
            }
        }
        asciiArt[i][j * 7] = '\0'; // Null-terminate the string
    }
}

// Function to display the ASCII art
void displayASCII(const char asciiArt[MAX_ASCII_ART_HEIGHT][ASCII_ART_WIDTH]) {
    for(int i = 0; i < MAX_ASCII_ART_HEIGHT; i++) {
        printf("%s\n", asciiArt[i]);
    }
    printf("\n");
}

// Main function to get user input and generate ASCII art
int main() {
    char text[100]; 
    char asciiArt[MAX_ASCII_ART_HEIGHT][ASCII_ART_WIDTH];

    printf("Welcome to the Peaceful Text to ASCII Art Generator!\n");
    printf("Please enter your text (A-Z): ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0'; // Remove newline character from input

    textToASCII(text, asciiArt);
    printf("\nHere is your ASCII art representation:\n");
    displayASCII(asciiArt);

    return 0;
}