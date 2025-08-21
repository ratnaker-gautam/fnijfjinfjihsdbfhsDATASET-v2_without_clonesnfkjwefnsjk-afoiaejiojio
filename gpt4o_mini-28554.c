//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

void countWords(char *line, int *wordCount) {
    char *token = strtok(line, " \t\n");
    while (token != NULL) {
        (*wordCount)++;
        token = strtok(NULL, " \t\n");
    }
}

void countVowels(char *line, int *vowelCount) {
    for (int i = 0; line[i] != '\0'; i++) {
        char ch = tolower(line[i]);
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
            (*vowelCount)++;
        }
    }
}

void countConsonants(char *line, int *consonantCount) {
    for (int i = 0; line[i] != '\0'; i++) {
        char ch = tolower(line[i]);
        if (isalpha(ch) && !(ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u')) {
            (*consonantCount)++;
        }
    }
}

void processLines(char lines[MAX_LINES][MAX_LENGTH], int lineCount) {
    int totalWords = 0, totalVowels = 0, totalConsonants = 0;

    for (int i = 0; i < lineCount; i++) {
        int wordCount = 0, vowelCount = 0, consonantCount = 0;
        
        countWords(lines[i], &wordCount);
        countVowels(lines[i], &vowelCount);
        countConsonants(lines[i], &consonantCount);

        totalWords += wordCount;
        totalVowels += vowelCount;
        totalConsonants += consonantCount;

        printf("Line %d: Words: %d, Vowels: %d, Consonants: %d\n", i + 1, wordCount, vowelCount, consonantCount);
    }

    printf("\nTotal: Words: %d, Vowels: %d, Consonants: %d\n", totalWords, totalVowels, totalConsonants);
}

int main() {
    char lines[MAX_LINES][MAX_LENGTH];
    int lineCount = 0;

    printf("Enter lines of text (press Ctrl+D to end input):\n");
    
    while (lineCount < MAX_LINES && fgets(lines[lineCount], MAX_LENGTH, stdin) != NULL) {
        lineCount++;
    }

    processLines(lines, lineCount);

    return 0;
}