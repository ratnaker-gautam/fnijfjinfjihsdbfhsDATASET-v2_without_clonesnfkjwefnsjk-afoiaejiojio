//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WORD_LIST_SIZE 1000

char *word_list[WORD_LIST_SIZE] = {
    "apple",
    "banana",
    "cherry",
    "date",
    "elderberry",
    "fig",
    "grape",
    "honeydew",
    "kiwi",
    "lemon",
    "mango",
    "nectarine",
    "orange",
    "pear",
    "quince",
    "raspberry",
    "strawberry",
    "tangerine",
    "watermelon",
    "xylophone",
    "yellow",
    "zebra"
};

int main() {
    int num_words = 0;
    double wpm = 0;
    int correct_words = 0;
    double accuracy = 0;
    int max_wpm = 0;
    double avg_wpm = 0;
    int start_time, end_time;
    char input_buffer[100];
    char *word;

    printf("Welcome to the Typing Speed Test!\n");
    printf("Press enter to begin...\n");
    fgets(input_buffer, 100, stdin);

    start_time = clock();

    while (1) {
        word = word_list[num_words];
        printf("%s", word);
        num_words++;

        fgets(input_buffer, 100, stdin);

        if (strcmp(input_buffer, word) == 0) {
            correct_words++;
        }

        if (num_words >= WORD_LIST_SIZE) {
            break;
        }
    }

    end_time = clock();

    wpm = (double)WORD_LIST_SIZE / (end_time - start_time) * 60;
    accuracy = (double)correct_words / WORD_LIST_SIZE * 100;

    if (wpm > max_wpm) {
        max_wpm = wpm;
    }

    avg_wpm = (double)num_words / (end_time - start_time) * 60;

    printf("\nTest complete!\n");
    printf("Words per minute: %.2f\n", wpm);
    printf("Accuracy: %.2f%%\n", accuracy);
    printf("Average words per minute: %.2f\n", avg_wpm);
    printf("Max words per minute: %.2f\n", max_wpm);

    return 0;
}