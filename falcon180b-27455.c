//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define WORD_LENGTH 10
#define MAX_TIME 60

char words[MAX_WORDS][WORD_LENGTH];
int num_words;

void generate_words() {
    srand(time(NULL));
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i][0] = rand() % 26 + 'a';
        for (int j = 1; j < WORD_LENGTH; j++) {
            words[i][j] = rand() % 26 + 'a';
        }
    }
    num_words = MAX_WORDS;
}

void display_words() {
    for (int i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

int main() {
    generate_words();
    display_words();
    int score = 0;
    int num_correct = 0;
    int num_incorrect = 0;
    int time_remaining = MAX_TIME;

    while (time_remaining > 0 && num_correct < num_words) {
        printf("Enter a word: ");
        char input[WORD_LENGTH];
        scanf("%s", input);
        if (strcmp(input, words[num_correct]) == 0) {
            score += 10;
            num_correct++;
        } else {
            score -= 5;
            num_incorrect++;
        }
        time_remaining--;
        printf("Time remaining: %d\n", time_remaining);
    }

    printf("Your final score is %d.\n", score);

    return 0;
}