//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 4

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

struct word words[MAX_WORDS];

int main() {
    srand(time(NULL));

    int num_words = rand() % (MAX_WORDS - 5) + 5;
    printf("Number of words: %d\n", num_words);

    for (int i = 0; i < num_words; i++) {
        int length = rand() % (MAX_WORD_LENGTH - MIN_WORD_LENGTH + 1) + MIN_WORD_LENGTH;
        char word[MAX_WORD_LENGTH];
        for (int j = 0; j < length; j++) {
            word[j] = tolower(rand() % 26 + 'a');
        }
        word[length] = '\0';
        strcpy(words[i].word, word);
        words[i].length = length;
    }

    int num_correct = 0;
    int num_incorrect = 0;
    int num_skipped = 0;
    int total_words = 0;

    printf("Press enter to start the test\n");
    getchar();

    while (1) {
        char input[MAX_WORD_LENGTH];
        fflush(stdin);
        fgets(input, MAX_WORD_LENGTH, stdin);
        total_words++;

        if (input[0] == '\n') {
            break;
        }

        int correct = 1;
        for (int i = 0; i < words[total_words - 1].length; i++) {
            if (tolower(input[i])!= words[total_words - 1].word[i]) {
                correct = 0;
                break;
            }
        }

        if (correct) {
            num_correct++;
        } else {
            num_incorrect++;
        }
    }

    printf("You typed %d words correctly, %d words incorrectly, and skipped %d words.\n", num_correct, num_incorrect, num_skipped);

    return 0;
}