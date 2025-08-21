//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORD_LENGTH 1000
#define NUM_WORDS 5
#define WPM_THRESHOLD 50

struct word {
    char text[MAX_WORD_LENGTH];
    int length;
};

void generate_word(struct word *word) {
    int i;
    for (i = 0; i < word->length; i++) {
        word->text[i] = rand() % 26 + 'a';
    }
    word->text[i] = '\0';
}

int main() {
    struct word words[NUM_WORDS];
    char user_input[MAX_WORD_LENGTH];
    int num_correct = 0, num_incorrect = 0, total_chars = 0;
    int i, j, k, wpm;

    srand(time(NULL));

    for (i = 0; i < NUM_WORDS; i++) {
        generate_word(&words[i]);
    }

    printf("Welcome to the Typing Speed Test!\n");

    for (i = 0; i < NUM_WORDS; i++) {
        printf("Word %d: %s\n", i+1, words[i].text);
        fflush(stdout);

        for (j = 0; j < words[i].length; j++) {
            printf("*");
        }
        printf("\n");

        fflush(stdout);

        total_chars += words[i].length;
    }

    printf("You typed %d characters with %d correct and %d incorrect.\n", total_chars, num_correct, num_incorrect);

    wpm = (int) (total_chars / (5.0 * NUM_WORDS));

    if (wpm >= WPM_THRESHOLD) {
        printf("Congratulations! You passed the test with a typing speed of %d WPM.\n", wpm);
    } else {
        printf("Sorry, you did not pass the test with a typing speed of %d WPM.\n", wpm);
    }

    return 0;
}