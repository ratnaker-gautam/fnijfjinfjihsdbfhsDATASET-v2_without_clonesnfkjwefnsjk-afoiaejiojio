//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_WORDS 100
#define MAX_TRIES 3

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

struct word words[MAX_WORDS];
int num_words = 0;

void add_word(char* word) {
    if (num_words >= MAX_WORDS) {
        printf("Error: maximum number of words reached\n");
        return;
    }
    strcpy(words[num_words].word, word);
    words[num_words].length = strlen(word);
    num_words++;
}

int main() {
    int i, j, k;
    char word[MAX_WORD_LENGTH];
    int word_length;
    int tries = MAX_TRIES;
    int correct = 0;
    int incorrect = 0;
    int total = 0;
    int wpm = 0;
    int accuracy = 0;

    printf("Welcome to the Typing Speed Test!\n");
    printf("Please enter some words to type:\n");
    while (num_words < MAX_WORDS && fgets(word, MAX_WORD_LENGTH, stdin)) {
        add_word(word);
    }
    if (num_words == 0) {
        printf("Error: no words entered\n");
        return 1;
    }

    printf("Enter the number of tries per word (1-3): ");
    scanf("%d", &tries);

    srand(time(NULL));
    for (i = 0; i < num_words; i++) {
        word_length = strlen(words[i].word);
        for (j = 0; j < tries; j++) {
            k = rand() % word_length;
            printf("%s (try %d): ", words[i].word + k, j + 1);
            if (fgets(word, MAX_WORD_LENGTH, stdin)) {
                if (strcmp(word, words[i].word + k) == 0) {
                    correct++;
                } else {
                    incorrect++;
                }
                total++;
            } else {
                printf("Error: input too long\n");
                return 1;
            }
        }
        if (correct > 0) {
            accuracy += (100.0 * correct) / total;
        }
    }

    wpm = (int)((total * 60) / (5.0 * tries * num_words));
    accuracy /= num_words;

    printf("\nResults:\n");
    printf("Words per minute: %d\n", wpm);
    printf("Accuracy: %.2f%%\n", accuracy);

    return 0;
}