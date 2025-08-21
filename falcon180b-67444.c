//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORD_LENGTH 15
#define MAX_WORDS 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void initWords(Word words[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].length = rand() % (MAX_WORD_LENGTH - 2) + 3;
        words[i].word[0] = 'a' + rand() % 26;
        int j;
        for (j = 1; j < words[i].length; j++) {
            words[i].word[j] = 'a' + rand() % 26;
        }
        words[i].word[words[i].length] = '\0';
    }
}

int main() {
    srand(time(NULL));
    Word words[MAX_WORDS];
    initWords(words);

    int correct = 0, incorrect = 0, total = 0;
    int currentWord = 0;
    char input[MAX_WORD_LENGTH + 1];
    int i;

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be typing %d words with a maximum length of %d characters.\n", MAX_WORDS, MAX_WORD_LENGTH);
    printf("Press enter to begin...\n");
    getchar();

    while (1) {
        printf("Word %d: ", currentWord + 1);
        for (i = 0; i < words[currentWord].length; i++) {
            printf("%c", words[currentWord].word[i]);
        }
        printf("\n");

        fgets(input, MAX_WORD_LENGTH + 1, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(words[currentWord].word, input) == 0) {
            correct++;
        } else {
            incorrect++;
        }

        total++;

        if (currentWord == MAX_WORDS - 1) {
            break;
        } else {
            currentWord++;
        }
    }

    printf("\nTest complete!\n");
    printf("Correct: %d\n", correct);
    printf("Incorrect: %d\n", incorrect);
    printf("Total: %d\n", total);

    return 0;
}