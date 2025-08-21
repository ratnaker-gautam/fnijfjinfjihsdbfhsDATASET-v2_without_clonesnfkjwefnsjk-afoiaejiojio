//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 50

// Function prototypes
void analyzeText(FILE *file);
void countCharacters(const char *line, int *vowelCount, int *consonantCount);
void transformText(char *line);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    analyzeText(file);
    fclose(file);
    return 0;
}

void analyzeText(FILE *file) {
    char line[MAX_LINE_LENGTH];
    int totalWords = 0, totalVowels = 0, totalConsonants = 0, totalSentences = 0;

    printf("Text Analysis:\n");
    
    while (fgets(line, sizeof(line), file)) {
        transformText(line);
        
        int vowelCount = 0, consonantCount = 0;
        countCharacters(line, &vowelCount, &consonantCount);

        totalWords += (vowelCount + consonantCount > 0) ? 1 : 0;
        totalVowels += vowelCount;
        totalConsonants += consonantCount;
        totalSentences += (strchr(line, '.') || strchr(line, '!') || strchr(line, '?')) ? 1 : 0;

        printf("%s", line);
    }

    printf("\nTotal Words: %d\n", totalWords);
    printf("Total Vowels: %d\n", totalVowels);
    printf("Total Consonants: %d\n", totalConsonants);
    printf("Total Sentences: %d\n", totalSentences);
}

void countCharacters(const char *line, int *vowelCount, int *consonantCount) {
    *vowelCount = 0;
    *consonantCount = 0;

    for (const char *p = line; *p != '\0'; p++) {
        char ch = tolower(*p);
        if (isalpha(ch)) {
            if (strchr("aeiou", ch)) {
                (*vowelCount)++;
            } else {
                (*consonantCount)++;
            }
        }
    }
}

void transformText(char *line) {
    for (char *p = line; *p != '\0'; p++) {
        if (isalpha(*p)) {
            *p = toupper(*p); // Transform all letters to uppercase
        }
    }
}