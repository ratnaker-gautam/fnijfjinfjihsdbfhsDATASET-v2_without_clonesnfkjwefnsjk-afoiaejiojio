//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_WORDS 20
#define WORD_LENGTH 5
#define TARGET_SPEED 20

void generate_word(char *word) {
    int i;
    for (i = 0; i < WORD_LENGTH; i++) {
        word[i] = 'a' + rand() % 26;
    }
    word[WORD_LENGTH] = '\0';
}

int main() {
    srand(time(NULL));
    char words[NUM_WORDS][WORD_LENGTH + 1];
    int i;
    for (i = 0; i < NUM_WORDS; i++) {
        generate_word(words[i]);
    }
    printf("Welcome to the Typing Speed Test\n");
    printf("You will be typing %d words with a target speed of %d WPM\n", NUM_WORDS, TARGET_SPEED);
    printf("Press ENTER to begin\n");
    getchar();
    int correct = 0;
    int total = 0;
    int start_time = time(NULL);
    int end_time = 0;
    int elapsed_time = 0;
    while (elapsed_time < 60) {
        int word_index = rand() % NUM_WORDS;
        char *word = words[word_index];
        printf("%s ", word);
        char input[WORD_LENGTH + 1];
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(word, input) == 0) {
            correct++;
        }
        total++;
        if (elapsed_time == 0) {
            end_time = time(NULL);
        }
        elapsed_time = end_time - start_time;
    }
    printf("\nTest complete\n");
    printf("You typed %d words correctly out of %d\n", correct, total);
    printf("Your typing speed is %d WPM\n", TARGET_SPEED * (correct * 5 + total * (WORD_LENGTH - 5)) / ((elapsed_time * 60) / 5));
    return 0;
}