//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORD_LENGTH 10
#define MAX_WORD_COUNT 50
#define MIN_WORD_LENGTH 3

struct word {
    char text[MAX_WORD_LENGTH];
    int length;
};

void generate_random_word(struct word *word) {
    int i = 0;
    char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    srand(time(NULL));
    while (i < MAX_WORD_LENGTH && rand() % 2 == 0) {
        word->text[i] = letters[rand() % 26];
        i++;
    }
    word->text[i] = '\0';
    word->length = i;
}

int main() {
    int word_count = 0;
    int correct_count = 0;
    int incorrect_count = 0;
    int total_count = 0;
    int current_word_index = 0;
    int score = 0;
    int wpm = 0;
    char input[MAX_WORD_LENGTH];
    struct word words[MAX_WORD_COUNT];

    printf("Welcome to the C Typing Speed Test!\n\n");

    for (int i = 0; i < MAX_WORD_COUNT; i++) {
        generate_random_word(&words[i]);
    }

    while (word_count < MAX_WORD_COUNT) {
        printf("Word %d: %s\n", word_count + 1, words[current_word_index].text);
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, words[current_word_index].text) == 0) {
            correct_count++;
        } else {
            incorrect_count++;
        }

        total_count += strlen(input);

        if (current_word_index == MAX_WORD_COUNT - 1) {
            break;
        } else {
            current_word_index++;
        }

        word_count++;
    }

    wpm = (int) (total_count / (5 * word_count));

    printf("\n\nTest complete!\n");
    printf("Correct words: %d\n", correct_count);
    printf("Incorrect words: %d\n", incorrect_count);
    printf("Total words: %d\n", total_count);
    printf("Words per minute: %d\n", wpm);

    return 0;
}