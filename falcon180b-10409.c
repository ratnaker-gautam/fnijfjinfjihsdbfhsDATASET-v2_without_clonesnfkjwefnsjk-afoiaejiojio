//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Donald Knuth
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 5

char words[MAX_WORDS][WORD_LENGTH + 1] = {"the", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog", "the", "cat", "sat", "on", "the", "mat", "the", "dog", "ate", "the", "cat", "the", "end"};
int numWords = sizeof(words) / sizeof(words[0]);

void shuffleWords(char words[][WORD_LENGTH + 1], int numWords) {
    for (int i = 0; i < numWords; i++) {
        int j = rand() % numWords;
        char temp[WORD_LENGTH + 1];
        strcpy(temp, words[i]);
        strcpy(words[i], words[j]);
        strcpy(words[j], temp);
    }
}

int main() {
    srand(time(NULL));
    shuffleWords(words, numWords);

    printf("Welcome to the Donald Knuth Typing Speed Test!\n");
    printf("In this test, you will be typing sentences from the book 'The Art of Computer Programming'.\n");
    printf("Each sentence has %d words and is %d characters long.\n", WORD_LENGTH, WORD_LENGTH * numWords + 1);
    printf("You will have 60 seconds to type as many sentences as possible.\n");
    printf("Press enter to begin:\n");

    char input[WORD_LENGTH * numWords + 1];
    fgets(input, sizeof(input), stdin);

    int score = 0;
    int correct = 0;
    int incorrect = 0;

    for (int i = 0; i < numWords; i++) {
        char word[WORD_LENGTH + 1] = {0};
        strncat(word, words[i], WORD_LENGTH);

        if (strstr(input, word)) {
            correct++;
        } else {
            incorrect++;
        }

        if (i == numWords - 1) {
            score = correct;
        }
    }

    printf("You typed %d sentences correctly and %d sentences incorrectly.\n", correct, incorrect);
    printf("Your final score is %d.\n", score);

    return 0;
}