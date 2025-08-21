//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCES 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_WORD_LENGTH];
    int numWords = 0;
    int i, j;
    
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';
        
        // Loop through each word in the line
        for (i = 0; i < strlen(line); i++) {
            // Check if the character is a letter
            if (isalpha(line[i])) {
                // Initialize the word count for this word
                j = 0;
                while (isalpha(line[i + j])) {
                    j++;
                }
                
                // Check if the word is already in the array
                bool found = false;
                for (int k = 0; k < numWords; k++) {
                    if (strcmp(words[k].word, line + i) == 0) {
                        words[k].count++;
                        found = true;
                        break;
                    }
                }
                
                // If the word is not in the array, add it
                if (!found) {
                    strcpy(words[numWords].word, line + i);
                    words[numWords].count = 1;
                    numWords++;
                }
            }
        }
    }
    
    // Print the word counts
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
    
    fclose(file);
    return 0;
}