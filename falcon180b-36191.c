//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORD_LENGTH 10
#define MAX_WORDS 100

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

void generate_words(struct word *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        int length = rand() % MAX_WORD_LENGTH + 1;
        char word[MAX_WORD_LENGTH];
        for (int j = 0; j < length; j++) {
            word[j] = rand() % 26 + 'a';
        }
        strcpy(words[i].word, word);
        words[i].length = length;
    }
}

int main() {
    int num_words = rand() % MAX_WORDS + 1;
    struct word words[MAX_WORDS];

    generate_words(words, num_words);

    int total_correct = 0;
    int total_attempts = 0;

    printf("C Typing Speed Test\n");
    printf("====================\n");

    for (int i = 0; i < num_words; i++) {
        int correct = 0;
        printf("Word %d: ", i + 1);
        fflush(stdout);
        char input[MAX_WORD_LENGTH];
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(words[i].word, input) == 0) {
            correct = 1;
            total_correct++;
        }
        total_attempts++;

        if (correct) {
            printf("Correct!\n");
        } else {
            printf("Incorrect.\n");
        }

        printf("Your accuracy is %.2f%%\n", (float)total_correct / total_attempts * 100);
    }

    return 0;
}