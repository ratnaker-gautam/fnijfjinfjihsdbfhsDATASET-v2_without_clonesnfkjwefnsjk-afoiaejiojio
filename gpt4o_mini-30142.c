//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1000
#define WORD_LEN 100

void countVowels(char *text, int *vowelCount) {
    char vowels[] = "aeiouAEIOU";
    for (int i = 0; i < strlen(text); i++) {
        if (strchr(vowels, text[i]) != NULL) {
            (*vowelCount)++;
        }
    }
}

void countWordOccurrences(char *text, char *word, int *wordCount) {
    char *currentWord;
    char tempText[MAX_LEN];
    strcpy(tempText, text);
    
    currentWord = strtok(tempText, " ,.!?;:\n");
    while (currentWord != NULL) {
        if (strcasecmp(currentWord, word) == 0) {
            (*wordCount)++;
        }
        currentWord = strtok(NULL, " ,.!?;:\n");
    }
}

void displayText(char *text) {
    printf("\nOriginal Text:\n%s", text);
    
    char upperText[MAX_LEN], lowerText[MAX_LEN];
    for (int i = 0; i < strlen(text); i++) {
        upperText[i] = toupper(text[i]);
        lowerText[i] = tolower(text[i]);
    }
    upperText[strlen(text)] = '\0';
    lowerText[strlen(text)] = '\0';

    printf("\nUppercase Text:\n%s", upperText);
    printf("\nLowercase Text:\n%s", lowerText);
}

int main() {
    char text[MAX_LEN];
    char word[WORD_LEN];
    int vowelCount = 0, wordCount = 0;

    printf("Welcome to the Grateful Text Processor!\n\n");
    printf("Please enter a paragraph of text (max %d characters):\n", MAX_LEN);
    fgets(text, MAX_LEN, stdin);

    countVowels(text, &vowelCount);
    
    printf("\nThank you for your beautiful input! How wonderful it is to celebrate language.\n");
    printf("Now, please enter a word to count its occurrences in the text:\n");
    fgets(word, WORD_LEN, stdin);
    word[strcspn(word, "\n")] = '\0';  // Remove the trailing newline character

    countWordOccurrences(text, word, &wordCount);
    displayText(text);
    
    printf("\nGratitude Report:\n");
    printf("Total number of vowels in your text: %d\n", vowelCount);
    printf("The word '%s' occurred %d times in your wonderful creation.\n", word, wordCount);

    printf("\nThank you for engaging with this text processing program. Your words hold power!\n");
    return 0;
}