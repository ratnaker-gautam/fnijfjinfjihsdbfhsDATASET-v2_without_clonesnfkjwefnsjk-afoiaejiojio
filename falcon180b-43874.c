//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_WORDS 50
#define WORD_LENGTH 10

char words[NUM_WORDS][WORD_LENGTH] = {
    "apple", "banana", "cherry", "date", "elderberry", "fig", "grape", "honeydew", "kiwi", "lemon",
    "mango", "nectarine", "orange", "pear", "quince", "raspberry", "strawberry", "tangerine", "watermelon",
    "xylophone", "yellow", "zebra", "abacus", "bicycle", "car", "dinosaur", "elephant", "flower", "guitar",
    "house", "igloo", "jacket", "kangaroo", "lamp", "mountain", "necklace", "orange", "piano", "queen",
    "rose", "sunflower", "train", "umbrella", "violin", "waterfall", "xylophone", "yellow", "zebra"
};

int main(int argc, char *argv[]) {
    int i, j, correct = 0, incorrect = 0, total = 0;
    char *word;
    time_t start, end;
    double elapsed;

    srand(time(NULL));
    for (i = 0; i < NUM_WORDS; i++) {
        word = words[i];
        for (j = 0; j < WORD_LENGTH; j++) {
            if (rand() % 2 == 0) {
                word[j] = toupper(word[j]);
            }
        }
    }

    printf("Enter your name: ");
    scanf("%s", argv[0]);

    printf("Press enter to begin the test.\n");
    getchar();

    start = time(NULL);
    while (total < NUM_WORDS) {
        i = rand() % NUM_WORDS;
        if (total == 0) {
            printf("\n");
        }
        printf("%s ", words[i]);
        total++;
        fflush(stdout);
    }

    end = time(NULL);
    elapsed = difftime(end, start);

    printf("\nTest complete!\n");
    printf("Your typing speed is %d words per minute.\n", (int)(NUM_WORDS / (elapsed / 60)));

    return 0;
}