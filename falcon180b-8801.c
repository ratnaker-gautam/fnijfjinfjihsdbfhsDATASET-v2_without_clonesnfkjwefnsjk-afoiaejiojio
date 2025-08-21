//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE *file;
    char word[MAX_WORD_LENGTH];
    char line[1000];
    Word words[MAX_WORDS];
    int numWords = 0;
    int i;
    
    // Open input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }
    
    // Read input file and count word occurrences
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            int j;
            for (j = 0; j < strlen(token); j++) {
                if (!isalpha(token[j])) {
                    token[j] = '\0';
                }
            }
            strcpy(word, token);
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }
    
    // Close input file
    fclose(file);
    
    // Open output file
    file = fopen("output.txt", "w");
    if (file == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }
    
    // Write corrected words to output file
    for (i = 0; i < numWords; i++) {
        if (words[i].count > 1) {
            fprintf(file, "%s (%d occurrences)\n", words[i].word, words[i].count);
        } else {
            fprintf(file, "%s\n", words[i].word);
        }
    }
    
    // Close output file
    fclose(file);
    
    return 0;
}