//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 200

int main() {
    char text[MAX_TEXT_LENGTH];
    int text_length = 0;

    printf("Ah, well met, my dear reader. Prepare for a tale of mystery and intrigue... Enter the text you wish me to transform into ASCII art:");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    text_length = strlen(text);

    // Calculate the number of rows and columns needed for the ASCII art
    int num_rows = (text_length + 1) / 20;
    int num_cols = 80;

    // Allocate memory for the ASCII art
    char **ascii_art = (char**)malloc(num_rows * sizeof(char*));
    for (int i = 0; i < num_rows; i++) {
        ascii_art[i] = (char*)malloc(num_cols * sizeof(char));
    }

    // Create the ASCII art
    int i = 0;
    for (int r = 0; r < num_rows; r++) {
        for (int c = 0; c < num_cols; c++) {
            ascii_art[r][c] = text[i] ? text[i] : ' ';
            i++;
        }
    }

    // Print the ASCII art
    printf("Here is the ASCII art I have created from your text:");
    for (int r = 0; r < num_rows; r++) {
        for (int c = 0; c < num_cols; c++) {
            printf("%c ", ascii_art[r][c]);
        }
        printf("\n");
    }

    // Free the memory
    for (int i = 0; i < num_rows; i++) {
        free(ascii_art[i]);
    }
    free(ascii_art);

    return 0;
}