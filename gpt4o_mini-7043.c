//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_WORDS 100
#define WORD_LENGTH 50

// A noble structure to hold the word and its count
typedef struct {
    char word[WORD_LENGTH];
    int count;
} WordCount;

// A royal function to sort the words based upon the count
void sortWords(WordCount *words, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (words[j].count < words[j + 1].count) {
                WordCount temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
}

// A quest to count the words in the grand text
void countWords(char *text, WordCount *wordCounts, int *count) {
    char *token = strtok(text, " \n,.!;:?");
    
    while (token != NULL) {
        // Check if the word is already registered
        int found = 0;
        for (int i = 0; i < *count; i++) {
            if (strcmp(wordCounts[i].word, token) == 0) {
                wordCounts[i].count++;
                found = 1;
                break;
            }
        }
        
        // If the word is new, register it into the count
        if (!found && *count < MAX_WORDS) {
            strcpy(wordCounts[*count].word, token);
            wordCounts[*count].count = 1;
            (*count)++;
        }
        
        token = strtok(NULL, " \n,.!;:?");
    }
}

// A prose for gathering the text
void gatherText(char *text) {
    printf("Speak your verses, noble scholar! End with a lone 'END'.\n");
    char line[MAX_TEXT_LENGTH];
    int length = 0;

    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strncmp(line, "END", 3) == 0) break;
        
        // Append the line to the grand text
        if (length + strlen(line) < MAX_TEXT_LENGTH) {
            strcat(text, line);
            length += strlen(line);
        } else {
            printf("Alas! The scroll is full.\n");
            break;
        }
    }
}

// The royal decree to display the word counts
void displayWordCounts(WordCount *wordCounts, int count) {
    printf("\n--- Word Count Overview ---\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
    printf("---------------------------\n");
}

// The noble main function to conjure the word count tool
int main(void) {
    char text[MAX_TEXT_LENGTH] = {0};
    WordCount wordCounts[MAX_WORDS];
    int count = 0;

    // Gather the words of the realm
    gatherText(text);
    
    // Count the words
    countWords(text, wordCounts, &count);

    // Sort words based on frequency
    sortWords(wordCounts, count);

    // Display the royal counts
    displayWordCounts(wordCounts, count);

    return 0;
}