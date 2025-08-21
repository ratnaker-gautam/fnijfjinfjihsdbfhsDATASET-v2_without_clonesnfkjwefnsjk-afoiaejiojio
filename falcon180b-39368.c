//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define MAX_USER_INPUT 100

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

int main() {
    srand(time(0));
    int num_words = rand() % MAX_WORDS + 1;
    struct word words[MAX_WORDS];

    for (int i = 0; i < num_words; i++) {
        char word[MAX_WORD_LENGTH];
        int length = rand() % MAX_WORD_LENGTH + 1;
        for (int j = 0; j < length; j++) {
            word[j] = rand() % 26 + 'a';
        }
        word[length] = '\0';
        strcpy(words[i].word, word);
        words[i].length = length;
    }

    int total_words = 0;
    int correct_words = 0;
    int incorrect_words = 0;

    printf("Welcome to the C Typing Speed Test!\n");
    printf("You will be typing %d words.\n", num_words);
    printf("Press enter to begin.\n");
    fflush(stdout);
    getchar();

    for (int i = 0; i < num_words; i++) {
        printf("%s\n", words[i].word);
        char user_input[MAX_USER_INPUT];
        fgets(user_input, MAX_USER_INPUT, stdin);
        int input_length = strlen(user_input);
        if (input_length == words[i].length && strcmp(user_input, words[i].word) == 0) {
            correct_words++;
        } else {
            incorrect_words++;
        }
        total_words++;
    }

    printf("You typed %d words correctly and %d words incorrectly.\n", correct_words, incorrect_words);
    printf("Your total typing speed is %d words per minute.\n", total_words / (60 * 5));

    return 0;
}