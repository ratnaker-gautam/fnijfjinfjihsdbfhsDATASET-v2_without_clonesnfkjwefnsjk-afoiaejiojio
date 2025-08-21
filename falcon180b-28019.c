//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

Word words[MAX_WORDS];
int numWords = 0;

void addWord(char *word) {
    if (numWords >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        return;
    }

    strcpy(words[numWords].word, word);
    words[numWords].length = strlen(word);

    numWords++;
}

int main() {
    srand(time(NULL));

    char input[MAX_WORD_LENGTH + 1];

    printf("Welcome to the Typing Speed Test!\n");
    printf("Please enter the words you want to type. Type 'done' when finished.\n");

    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (strcmp(input, "done") == 0) {
            break;
        }

        char *word = strtok(input, " \n");
        while (word!= NULL) {
            addWord(word);
            word = strtok(NULL, " \n");
        }
    }

    printf("\nThe test will begin in 3 seconds...\n");

    for (int i = 0; i < 3; i++) {
        printf("%d...\n", 3 - i);
        sleep(1);
    }

    int score = 0;
    int correct = 0;

    for (int i = 0; i < numWords; i++) {
        printf("\nType '%s': ", words[i].word);

        char input[MAX_WORD_LENGTH + 1];
        fgets(input, sizeof(input), stdin);

        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, words[i].word) == 0) {
            correct++;
        }

        score += strlen(input);

        printf("\n");
    }

    int wpm = (score / 5) * 60;
    int accuracy = (float)correct / numWords * 100;

    printf("\nResults:\n");
    printf("Score: %d\n", score);
    printf("Words per minute: %d\n", wpm);
    printf("Accuracy: %d%%\n", accuracy);

    return 0;
}