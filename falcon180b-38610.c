//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 500

char *words[] = {
    "the", "quick", "brown", "fox", "jumps",
    "over", "the", "lazy", "dog", "the",
    "cat", "in", "the", "hat", "the",
    "bat", "flies", "at", "night", "the",
    "cow", "jumped", "over", "the", "moon",
    "the", "dog", "chased", "the", "cat",
    "the", "cat", "chased", "the", "dog",
    "the", "dog", "chased", "the", "cat",
    "the", "cat", "chased", "the", "dog",
    "the", "dog", "chased", "the", "cat"
};

int main() {
    srand(time(NULL));
    int num_words = rand() % MAX_WORDS + 1;
    int correct_words = 0;
    int total_words = 0;
    int wrong_words = 0;
    int score = 0;
    int speed = 0;
    int start_time = clock();

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will have 60 seconds to type as many words as possible.\n");
    printf("Press ENTER to begin...\n");
    getchar();

    for (int i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
        fflush(stdout);
        char input[100];
        fgets(input, 100, stdin);
        int len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
        if (strcmp(input, words[i]) == 0) {
            correct_words++;
        }
        total_words++;
    }

    printf("\nTime's up! Here are your results:\n");
    printf("Correct words: %d\n", correct_words);
    printf("Total words: %d\n", total_words);
    printf("Wrong words: %d\n", wrong_words);
    printf("Score: %d%%\n", (int)((float)correct_words / total_words * 100));
    printf("Speed: %d words per minute\n", speed);

    return 0;
}