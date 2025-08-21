//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILENAME 100
#define MAX_WORD_LENGTH 25

// Structure to hold word count data
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function prototypes
void displayWordCounts(WordCount *words, int totalWords);
void countWordsInFile(const char *filename);
char *trimWhitespaces(char *str);
int isWordCharacter(char c);

int main() {
    char filename[MAX_FILENAME];

    printf("Enter the name of the file to count words from: ");
    fgets(filename, MAX_FILENAME, stdin);
    
    // Remove newline character from the end of filename
    filename[strcspn(filename, "\n")] = 0;

    countWordsInFile(filename);
    
    return 0;
}

// Counts words in the specified file
void countWordsInFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    WordCount *words = malloc(1000 * sizeof(WordCount)); // Array to hold word counts
    if (!words) {
        printf("Error: Memory allocation failed.\n");
        fclose(file);
        return;
    }
    
    int totalWords = 0;
    char buffer[1024];

    while (fgets(buffer, sizeof(buffer), file)) {
        char *token = strtok(buffer, " \t\n");
        while (token != NULL) {
            token = trimWhitespaces(token);
            if (strlen(token) > 0) {
                // Check if the token is a valid word
                int isValidWord = 1;
                for (int i = 0; token[i] != '\0'; i++) {
                    if (!isWordCharacter(token[i]) && token[i] != '\'') {
                        isValidWord = 0;
                        break;
                    }
                }
                if (isValidWord) {
                    // Check if the word is already in the array
                    int found = 0;
                    for (int i = 0; i < totalWords; i++) {
                        if (strcmp(words[i].word, token) == 0) {
                            words[i].count++;
                            found = 1;
                            break;
                        }
                    }

                    // If not found, add it to the list
                    if (!found) {
                        strcpy(words[totalWords].word, token);
                        words[totalWords].count = 1;
                        totalWords++;
                    }
                }
            }
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);
    displayWordCounts(words, totalWords);
    free(words);
}

// Trims whitspaces and returns the trimmed string
char *trimWhitespaces(char *str) {
    char *end;

    // Trim leading space
    while (isspace((unsigned char)*str)) str++;

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    // Null terminate after trimming
    *(end + 1) = '\0';

    return str;
}

// Checks if a character is part of a word
int isWordCharacter(char c) {
    return isalpha((unsigned char)c) || isdigit((unsigned char)c);
}

// Displays the counts of the words
void displayWordCounts(WordCount *words, int totalWords) {
    printf("\nWord Count Summary:\n");
    printf("--------------------\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
    printf("--------------------\n");
    printf("Total unique words: %d\n", totalWords);
}