//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int score = 0, correct = 0, incorrect = 0;
    int choice;
    char *text = "The quick brown fox jumps over the lazy dog. ";
    char *word = "The quick brown fox jumps over the lazy dog. ";
    char *typed_text = malloc(1000 * sizeof(char));
    char *typed_word = malloc(100 * sizeof(char));
    int length = strlen(text);
    int word_length = strlen(word);
    int cursor_position = 0;
    int word_cursor_position = 0;
    int time_limit = 60;
    int time_remaining = time_limit;
    int word_time_limit = 10;
    int word_time_remaining = word_time_limit;
    int start_time = time(NULL);
    int elapsed_time = 0;

    srand(time(NULL));

    printf("Welcome to the Surrealist Typing Speed Test!\n");
    printf("You will be typing the following sentence:\n");
    printf("%s\n", text);
    printf("Press enter to begin.\n");
    getchar();

    while (elapsed_time < time_limit) {
        if (time_remaining == 0) {
            printf("Time's up! Your final score is %d.\n", score);
            break;
        }
        printf("Type the following word within %d seconds:\n", word_time_limit);
        for (int i = 0; i < word_length; i++) {
            typed_word[i] = word[i];
        }
        typed_word[word_length] = '\0';
        printf("%s\n", typed_word);
        fflush(stdout);
        word_cursor_position = 0;
        while (typed_word[word_cursor_position]!= '\0' &&
               typed_text[cursor_position]!= '\0' &&
               typed_word[word_cursor_position] == typed_text[cursor_position]) {
            word_cursor_position++;
            cursor_position++;
        }
        if (typed_word[word_cursor_position] == '\0' &&
            typed_text[cursor_position] == '\0') {
            correct++;
            score++;
        } else {
            incorrect++;
        }
        word_time_remaining--;
        if (word_time_remaining == 0) {
            printf("Time's up! Your final score is %d.\n", score);
            break;
        }
        elapsed_time++;
    }

    free(typed_text);
    free(typed_word);

    return 0;
}