//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 50
#define MAX_WORD_LEN 20
#define MAX_TEST_TIME 60

int main() {
    srand(time(0));
    char words[MAX_WORDS][MAX_WORD_LEN];
    int num_words = 0;
    int word_len;
    char word[MAX_WORD_LEN];

    // Fill words array with random words
    for (int i = 0; i < MAX_WORDS; i++) {
        word_len = rand() % 10 + 1;
        for (int j = 0; j < word_len; j++) {
            word[j] = rand() % 26 + 'a';
        }
        word[word_len] = '\0';
        strcpy(words[i], word);
        num_words++;
    }

    // Display instructions and start timer
    printf("You have %d seconds to type as many words as you can.\n", MAX_TEST_TIME);
    printf("Press enter when you're ready to begin.\n");
    getchar();
    clock_t start_time = clock();

    // Start typing test
    char input[MAX_WORD_LEN];
    int correct_words = 0;
    while (clock() - start_time < MAX_TEST_TIME * CLOCKS_PER_SEC) {
        fgets(input, MAX_WORD_LEN, stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(input, words[num_words - 1]) == 0) {
            correct_words++;
            num_words--;
        } else {
            printf("Incorrect!\n");
        }
    }

    // Display results
    printf("Test complete!\n");
    printf("You typed %d words correctly in %d seconds.\n", correct_words, MAX_TEST_TIME);
    printf("Your typing speed is %d words per minute.\n", (int)(((float)correct_words / MAX_TEST_TIME) * 60));

    return 0;
}