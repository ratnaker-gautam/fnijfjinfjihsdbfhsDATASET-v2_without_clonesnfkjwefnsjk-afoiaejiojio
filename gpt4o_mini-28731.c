//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function Prototypes
void countWordsAndLines(const char *filename);
void displayCounts(int lines, int words, int characters);

// Main Function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    countWordsAndLines(argv[1]);
    return EXIT_SUCCESS;
}

// Function to Count Words and Lines
void countWordsAndLines(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    int lines = 0, words = 0, characters = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        lines++; // Counting lines
        characters += strlen(line); // Counting characters

        int inWord = 0;
        for (int i = 0; line[i] != '\0'; i++) {
            if (isspace(line[i])) {
                if (inWord) {
                    inWord = 0; // End of a word
                }
            } else {
                if (!inWord) {
                    inWord = 1; // Beginning of a word
                    words++; // Counting words
                }
            }
        }
    }

    fclose(file);
    displayCounts(lines, words, characters);
}

// Function to Display the Results
void displayCounts(int lines, int words, int characters) {
    printf("✨ Word Count Tool Results ✨\n");
    printf("--------------------------------\n");
    printf("Lines: \t\t\t\t %d\n", lines);
    printf("Words: \t\t\t\t %d\n", words);
    printf("Characters: \t\t\t %d\n", characters);
    printf("--------------------------------\n");
    printf("🌟 Thank you for using the Word Count Tool! 🌟\n");
}