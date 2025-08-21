//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 10

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

void generate_words(struct word words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        int length = rand() % MAX_WORD_LENGTH + 1;
        for (int j = 0; j < length; j++) {
            words[i].word[j] = rand() % 26 + 'a';
        }
        words[i].length = length;
    }
}

int main() {
    srand(time(NULL));

    struct word words[MAX_WORDS];
    generate_words(words);

    int score = 0;
    int missed_words = 0;

    for (int i = 0; i < MAX_WORDS; i++) {
        printf("Word %d: ", i + 1);
        for (int j = 0; j < words[i].length; j++) {
            printf("_");
        }
        printf("\n");

        char input[MAX_WORD_LENGTH];
        fgets(input, sizeof(input), stdin);

        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, words[i].word) == 0) {
            score++;
        } else {
            missed_words++;
        }

        printf("You typed: %s\n", input);
    }

    printf("\nYour final score is: %d/%d\n", score, MAX_WORDS);

    return 0;
}