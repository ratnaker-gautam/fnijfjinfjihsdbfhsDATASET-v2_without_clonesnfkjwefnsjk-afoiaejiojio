//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// Function to count vowels and consonants in a string
void countVowelsAndConsonants(const char *line, int *vowelCount, int *consonantCount) {
    if (*line == '\0') {
        return;
    }

    char currentChar = tolower(*line);
    if (isalpha(currentChar)) {
        if (currentChar == 'a' || currentChar == 'e' || currentChar == 'i' || currentChar == 'o' || currentChar == 'u') {
            (*vowelCount)++;
        } else {
            (*consonantCount)++;
        }
    }

    countVowelsAndConsonants(line + 1, vowelCount, consonantCount);
}

// Recursive function to read lines from a file and process each line
void processLines(FILE *file) {
    char buffer[256];
    if (fgets(buffer, sizeof(buffer), file) != NULL) {
        int vowCount = 0, consCount = 0;
        
        countVowelsAndConsonants(buffer, &vowCount, &consCount);
        
        printf("Line: %sVowels: %d, Consonants: %d\n", buffer, vowCount, consCount);
        
        // Recursive call for the next line
        processLines(file);
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    processLines(file);

    fclose(file);
    return 0;
}