//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_SENTENCES 5
#define MAX_LENGTH 200
#define TIME_LIMIT 60

const char *sentences[MAX_SENTENCES] = {
    "The quick brown fox jumps over the lazy dog.",
    "C programming is fun and challenging.",
    "Typing speed will improve with practice.",
    "Consistency is key to mastering skills.",
    "Always keep learning new things."
};

void display_instructions() {
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will have %d seconds to type as many sentences as you can.\n", TIME_LIMIT);
    printf("Type the following sentences as accurately as possible:\n");
}

void choose_sentence(char *sentence, int index) {
    strcpy(sentence, sentences[index]);
}

void start_test() {
    char input[MAX_LENGTH];
    char target[MAX_LENGTH];
    int typed_count = 0;
    time_t start_time, elapsed_time;
    
    display_instructions();

    for (int i = 0; i < MAX_SENTENCES; i++) {
        choose_sentence(target, i);
        printf("%d: %s\n", i + 1, target);
        printf("Start typing (you have %d seconds):\n", TIME_LIMIT);

        start_time = time(NULL);
        fgets(input, sizeof(input), stdin);
        elapsed_time = time(NULL) - start_time;

        if (elapsed_time > TIME_LIMIT) {
            printf("Time's up! You can't type anymore!\n");
            break;
        }

        // Check if the input matches the target sentence
        if (strncmp(input, target, strlen(target)) == 0) {
            printf("Correct! You've typed sentence %d successfully.\n", i + 1);
            typed_count++;
        } else {
            printf("Incorrect! You typed: '%s', but the correct sentence was: '%s'\n", input, target);
        }
    }

    printf("\nTest finished! You successfully typed %d sentence(s).\n", typed_count);
}

int main() {
    start_test();
    return 0;
}