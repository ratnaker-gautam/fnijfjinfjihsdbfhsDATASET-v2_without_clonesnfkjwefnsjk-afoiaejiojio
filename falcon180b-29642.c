//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_WORDS 10

char *words[NUM_WORDS] = {
    "apple",
    "banana",
    "cherry",
    "date",
    "elderberry",
    "fig",
    "grape",
    "honeydew",
    "kiwi",
    "lemon"
};

int main() {
    srand(time(NULL));
    int word_index = rand() % NUM_WORDS;
    char *word = words[word_index];
    printf("Type the word: %s\n", word);
    fflush(stdout);

    char input_buffer[100];
    int correct_chars = 0;
    int total_chars = strlen(word);
    int num_wrong = 0;

    for (int i = 0; i < total_chars; i++) {
        char correct_char = word[i];
        char typed_char;
        int typed_correctly = 0;
        while (!typed_correctly) {
            typed_char = getchar();
            if (typed_char == correct_char) {
                typed_correctly = 1;
                correct_chars++;
            } else {
                num_wrong++;
            }
        }
    }

    double accuracy = (double)correct_chars / total_chars;
    printf("You typed %d correct characters out of %d total (%.2f%%).\n", correct_chars, total_chars, accuracy * 100);
    fflush(stdout);

    return 0;
}