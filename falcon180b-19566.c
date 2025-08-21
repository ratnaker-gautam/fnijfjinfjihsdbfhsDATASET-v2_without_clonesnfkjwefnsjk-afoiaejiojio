//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 10
#define MIN_WPM 20
#define MAX_WPM 200

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int length;
} Word;

int main() {
    srand(time(NULL));
    int numWords = rand() % MAX_WORDS + 1;
    Word words[numWords];
    for (int i = 0; i < numWords; i++) {
        int length = rand() % MAX_WORD_LENGTH + 1;
        char word[MAX_WORD_LENGTH + 1];
        for (int j = 0; j < length; j++) {
            word[j] = 'a' + rand() % 26;
        }
        word[length] = '\0';
        strcpy(words[i].word, word);
        words[i].length = length;
    }
    int wpm = MIN_WPM;
    int totalWords = 0;
    int correctWords = 0;
    int incorrectWords = 0;
    int currentWordIndex = 0;
    char input[MAX_WORD_LENGTH + 1];
    char correctInput[MAX_WORD_LENGTH + 1];
    char incorrectInput[MAX_WORD_LENGTH + 1];
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be presented with words to type.\n");
    printf("Press enter after typing each word.\n");
    fflush(stdout);
    while (totalWords < numWords) {
        printf("Word %d: ", totalWords + 1);
        printf("%s\n", words[currentWordIndex].word);
        fflush(stdout);
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Error reading input.\n");
            return 1;
        }
        input[strcspn(input, "\r\n")] = '\0';
        totalWords++;
        if (strlen(input) == words[currentWordIndex].length && strcmp(input, words[currentWordIndex].word) == 0) {
            correctWords++;
        } else {
            incorrectWords++;
        }
        if (totalWords == numWords) {
            break;
        } else {
            currentWordIndex = (currentWordIndex + 1) % numWords;
        }
    }
    wpm = (correctWords * MAX_WPM) / (totalWords * (words[currentWordIndex].length + 1));
    printf("You typed %d words correctly out of %d.\n", correctWords, totalWords);
    printf("Your typing speed is %d words per minute.\n", wpm);
    printf("Incorrect words:\n");
    for (int i = 0; i < incorrectWords; i++) {
        strcpy(incorrectInput, words[i + currentWordIndex].word);
        printf("%s\n", incorrectInput);
    }
    return 0;
}