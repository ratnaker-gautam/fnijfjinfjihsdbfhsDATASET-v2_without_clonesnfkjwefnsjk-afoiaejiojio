//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_WORDS 50

char *words[] = {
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
    "zebra",
    "abacus",
    "bicycle",
    "catamaran",
    "dandelion",
    "elephant",
    "firetruck",
    "giraffe",
    "hamburger",
    "icecream",
    "jellyfish",
    "kangaroo",
    "lion",
    "monkey",
    "necktie",
    "ostrich",
    "penguin",
    "queen",
    "rainbow",
    "sunflower",
    "tornado",
    "umbrella",
    "violin",
    "waterfall",
    "xylophone",
    "yellow",
    "zeppelin"
};

int main() {
    srand(time(NULL));
    int score = 0;
    int i;
    char word[20];
    for (i = 0; i < NUM_WORDS; i++) {
        int word_length = rand() % 20 + 1;
        strncpy(word, words[i], word_length);
        word[word_length] = '\0';
        printf("Type the following word: %s\n", word);
        fflush(stdout);
        char input[100];
        fgets(input, 100, stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(input, word) == 0) {
            score++;
        }
    }
    printf("Your final score is: %d\n", score);
    return 0;
}