//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WORDS_COUNT 10
#define WORDS_LENGTH_MAX 50

void printWord(char *word) {
    printf("\nType the following word: ");
    fflush(stdout);
    for (int i = 0; i < strlen(word); i++) {
        printf("%c", word[i]);
        fflush(stdout);
        usleep(50000);
    }
}

int main() {
    clock_t start, end;
    double elapsed_time;
    int correct_count = 0;
    char user_input[WORDS_LENGTH_MAX];
    char *words[WORDS_COUNT];

    srand(time(NULL));

    // Load word list from file or generate it programmatically
    // Here we assume that the words are defined as constants
    words[0] = "apple";
    words[1] = "banana";
    words[2] = "cherry";
    words[3] = "date";
    words[4] = "elderberry";
    words[5] = "fig";
    words[6] = "grape";
    words[7] = "honeydew";
    words[8] = "kiwi";
    words[9] = "lemon";

    for (int i = 0; i < WORDS_COUNT; i++) {
        printWord(words[i]);
        scanf("%s", user_input);

        if (strcmp(user_input, words[i]) == 0) {
            correct_count++;
        }

        start = clock();
        printf("Word %d typed correctly!\n", i + 1);
        end = clock();
        elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Time taken to type the word: %.10f seconds\n", elapsed_time);
    }

    printf("\nTotal correct words: %d", correct_count);

    return 0;
}