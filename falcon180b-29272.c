//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define MAX_USER_LENGTH 50
#define NUM_TESTS 10
#define WPM_THRESHOLD 40

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

typedef struct {
    char text[MAX_USER_LENGTH];
    int length;
} UserText;

int main() {
    srand(time(0));
    Word words[MAX_WORDS];
    int numWords = 0;
    FILE *dictFile = fopen("dictionary.txt", "r");
    if (dictFile == NULL) {
        printf("Error: Could not open dictionary file.\n");
        return 1;
    }
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, dictFile)!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Dictionary file is too large.\n");
            fclose(dictFile);
            return 1;
        }
        line[strcspn(line, "\n")] = '\0';
        words[numWords].length = strlen(line);
        strcpy(words[numWords].word, line);
        numWords++;
    }
    fclose(dictFile);
    printf("Welcome to the C Typing Speed Test!\n");
    printf("You will be presented with %d words to type.\n", numWords);
    printf("Each word must be typed correctly and within the time limit.\n");
    printf("You will be given %d seconds to type each word.\n", 60 / WPM_THRESHOLD);
    printf("To begin, press Enter:\n");
    getchar();
    int correctWords = 0;
    int incorrectWords = 0;
    int totalWords = 0;
    for (int i = 0; i < numWords; i++) {
        Word currentWord = words[i];
        printf("Type the following word within %d seconds: %s\n", 60 / WPM_THRESHOLD, currentWord.word);
        fflush(stdout);
        char userText[MAX_USER_LENGTH];
        fgets(userText, MAX_USER_LENGTH, stdin);
        userText[strcspn(userText, "\n")] = '\0';
        if (strcmp(userText, currentWord.word) == 0) {
            printf("Correct!\n");
            correctWords++;
        } else {
            printf("Incorrect.\n");
            incorrectWords++;
        }
        totalWords++;
    }
    printf("Test complete.\n");
    printf("You typed %d words correctly and %d words incorrectly.\n", correctWords, incorrectWords);
    printf("Your typing speed is %d words per minute.\n", totalWords / (60 / WPM_THRESHOLD));
    return 0;
}