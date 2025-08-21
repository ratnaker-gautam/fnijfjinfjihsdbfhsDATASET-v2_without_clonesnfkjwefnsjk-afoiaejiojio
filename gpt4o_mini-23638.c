//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_TEXT_LENGTH 1024

// Function prototypes
void toUpperCase(char *str);
void processText(const char *inputText, char *outputText);
void analyzeText(const char *text);
void printText(char *text);
void searchWord(const char *text, const char *word);

int main() {
    char inputText[MAX_TEXT_LENGTH];
    char outputText[MAX_TEXT_LENGTH];

    // The introductory dialogue of Sherlock Holmes
    printf("Elementary, my dear Watson. Today we shall engage in a textual analysis.\n");

    // Sample input text
    printf("Please enter some text for analysis (type 'END' to finish):\n");
    while (fgets(inputText, sizeof(inputText), stdin) != NULL) {
        if (strcmp(inputText, "END\n") == 0)
            break;
        strcat(outputText, inputText);
    }

    // Process the input text and convert to upper case
    processText(outputText, outputText);
    printf("Processed Text:\n");
    printText(outputText);
    
    // Analyze the text
    analyzeText(outputText);

    // Searching words in the text
    char wordToFind[MAX_LINE_LENGTH];
    printf("Enter a word to search in the text (type 'EXIT' to quit): ");
    while (fgets(wordToFind, sizeof(wordToFind), stdin) != NULL) {
        if (strcmp(wordToFind, "EXIT\n") == 0)
            break;

        // Remove the newline character
        wordToFind[strcspn(wordToFind, "\n")] = 0;
        searchWord(outputText, wordToFind);
        printf("Enter a word to search in the text (type 'EXIT' to quit): ");
    }

    printf("The investigation comes to a close, but the mystery of words shall never end.\n");
    return 0;
}

void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

void processText(const char *inputText, char *outputText) {
    strcpy(outputText, inputText);
    toUpperCase(outputText);
}

void analyzeText(const char *text) {
    int vowels = 0, consonants = 0;

    for (int i = 0; text[i]; i++) {
        char c = tolower(text[i]);
        if (isalpha(c)) {
            if (strchr("aeiou", c))
                vowels++;
            else
                consonants++;
        }
    }

    printf("Analysis Result:\n");
    printf("Count of Vowels: %d\n", vowels);
    printf("Count of Consonants: %d\n", consonants);
}

void printText(char *text) {
    printf("%s", text);
}

void searchWord(const char *text, const char *word) {
    int count = 0;
    const char *temp = text;
    int wordLength = strlen(word);

    while ((temp = strstr(temp, word)) != NULL) {
        count++;
        temp += wordLength;  // Move past the last found word
    }

    if (count > 0) {
        printf("The word '%s' was found %d times in the text.\n", word, count);
    } else {
        printf("The word '%s' was not found in the text.\n", word);
    }
}