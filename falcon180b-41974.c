//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    char *text = "The quick brown fox jumps over the lazy dog. ";
    int text_length = strlen(text);
    int words_typed = 0;
    int correct_words = 0;
    int incorrect_words = 0;
    int total_chars_typed = 0;
    int correct_chars = 0;
    int incorrect_chars = 0;
    int backspaces = 0;
    int wpm = 0;
    int accuracy = 0;
    int start_time, end_time;
    srand(time(NULL));
    start_time = clock();

    printf("Welcome to the typing speed test!\n");
    printf("You will be typing the following text:\n%s\n", text);
    printf("Press enter when you are ready to begin.\n");
    getchar();

    while (1) {
        char user_input[100];
        fgets(user_input, 100, stdin);
        int input_length = strlen(user_input);

        if (input_length == 1 && user_input[0] == '\n') {
            break;
        }

        if (input_length > 1) {
            words_typed++;
            correct_words += (strcmp(user_input, text) == 0);
            incorrect_words += (strcmp(user_input, text)!= 0);

            total_chars_typed += input_length;
            correct_chars += input_length - backspaces;
            incorrect_chars += backspaces;

            if (input_length > text_length) {
                backspaces = input_length - text_length;
            } else {
                backspaces = 0;
            }
        }
    }

    end_time = clock() - start_time;
    wpm = (60 * text_length) / (end_time / CLOCKS_PER_SEC);
    accuracy = ((float) correct_chars / total_chars_typed) * 100;

    printf("Results:\n");
    printf("Words typed: %d\n", words_typed);
    printf("Correct words: %d\n", correct_words);
    printf("Incorrect words: %d\n", incorrect_words);
    printf("Total characters typed: %d\n", total_chars_typed);
    printf("Correct characters: %d\n", correct_chars);
    printf("Incorrect characters: %d\n", incorrect_chars);
    printf("Backspaces: %d\n", backspaces);
    printf("Words per minute: %d\n", wpm);
    printf("Accuracy: %.2f%%\n", accuracy);

    return 0;
}