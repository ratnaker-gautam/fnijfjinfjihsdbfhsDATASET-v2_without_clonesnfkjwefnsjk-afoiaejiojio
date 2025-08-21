//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define WPM_THRESHOLD 50

struct word {
    char text[MAX_WORD_LENGTH];
    int length;
};

void generate_random_word(struct word *word) {
    int i;
    for (i = 0; i < word->length; i++) {
        word->text[i] = 'a' + rand() % 26;
    }
    word->text[word->length] = '\0';
}

int main() {
    int num_words, i, correct_words = 0, total_words = 0, wpm = 0;
    char input[MAX_WORD_LENGTH];
    struct word words[MAX_WORDS];
    time_t start_time, end_time;

    srand(time(NULL));

    // Initialize random words
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].length = rand() % (MAX_WORD_LENGTH - 3) + 3;
        generate_random_word(&words[i]);
    }

    printf("Welcome to the Sherlock Holmes Typing Speed Test!\n");
    printf("You will be presented with a series of words to type.\n");
    printf("Type each word accurately and press enter to move on.\n");
    printf("Aim for a speed of at least %d words per minute!\n\n", WPM_THRESHOLD);

    num_words = rand() % MAX_WORDS + 1; // Random number of words between 1 and MAX_WORDS

    start_time = time(NULL);

    for (i = 0; i < num_words; i++) {
        printf("Word %d: %s\n", i + 1, words[i].text);
        fgets(input, MAX_WORD_LENGTH, stdin);
        if (strcmp(input, words[i].text) == 0) {
            correct_words++;
        }
        total_words++;
    }

    end_time = time(NULL);
    wpm = (double)total_words / ((end_time - start_time) / 60.0);

    if (wpm >= WPM_THRESHOLD) {
        printf("Congratulations! You passed the test with a speed of %.2f WPM!\n", wpm);
    } else {
        printf("Sorry, you did not pass the test with a speed of %.2f WPM.\n", wpm);
    }

    return 0;
}