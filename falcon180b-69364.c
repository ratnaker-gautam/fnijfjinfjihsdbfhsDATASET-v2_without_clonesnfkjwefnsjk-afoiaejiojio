//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 10

typedef struct {
    char word[MAX_WORD_LEN];
    int length;
} Word;

Word words[MAX_WORDS];
int numWords;

void generateWords() {
    srand(time(NULL));
    for (int i = 0; i < MAX_WORDS; i++) {
        int length = rand() % MAX_WORD_LEN + 1;
        char word[MAX_WORD_LEN];
        for (int j = 0; j < length; j++) {
            word[j] = 'a' + rand() % 26;
        }
        strcpy(words[i].word, word);
        words[i].length = length;
    }
    numWords = MAX_WORDS;
}

void shuffleWords() {
    for (int i = 0; i < numWords - 1; i++) {
        int j = rand() % numWords;
        Word temp = words[i];
        words[i] = words[j];
        words[j] = temp;
    }
}

int main() {
    generateWords();
    shuffleWords();

    int score = 0;
    int wrong = 0;
    int total = 0;
    int timeLeft = 60;

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will have %d seconds to type as many words as possible.\n", timeLeft);
    printf("Press ENTER to begin.\n");
    getchar();

    while (timeLeft > 0 && numWords > 0) {
        Word currentWord = words[numWords - 1];
        printf("%s ", currentWord.word);
        fflush(stdout);

        char input[MAX_WORD_LEN];
        fgets(input, MAX_WORD_LEN, stdin);

        int len = strlen(input);
        if (len == currentWord.length && strcmp(input, currentWord.word) == 0) {
            score++;
        } else {
            wrong++;
        }

        total++;
        if (total % 10 == 0 && timeLeft > 0) {
            timeLeft--;
            printf("\n%d seconds remaining.\n", timeLeft);
        }

        if (numWords > 1 && total % (numWords - 1) == 0) {
            numWords--;
            shuffleWords();
        }
    }

    printf("\nTime's up! Your final score is %d out of %d.\n", score, total - wrong);

    return 0;
}