//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WORDS 100
#define WORD_LENGTH 10

char *words[WORDS] = {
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
    "peach",
    "plum",
    "quince",
    "raspberry",
    "strawberry",
    "tangerine",
    "watermelon",
    "xylophone",
    "yellow",
    "zebra",
};

int main() {
    int i, j, correct = 0;
    char input[WORD_LENGTH];

    srand(time(NULL));
    for (i = 0; i < WORDS; i++) {
        j = rand() % WORDS;
        words[i] = words[j];
        words[j] = words[i];
    }

    printf("Welcome to the C Typing Speed Test!\n");
    printf("You will be typing %d words.\n", WORDS);
    printf("Type each word as accurately and quickly as possible.\n");
    printf("Press enter after each word.\n");

    for (i = 0; i < WORDS; i++) {
        printf("%s: ", words[i]);
        fgets(input, WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(input, words[i]) == 0) {
            correct++;
        }
    }

    printf("\nYou typed %d out of %d words correctly.\n", correct, WORDS);

    return 0;
}