//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 5

int main() {
    int *fortunes, num, index;
    char *fortune_strings[NUM_FORTUNES];

    srand(time(NULL));

    fortunes = (int *)calloc(NUM_FORTUNES, sizeof(int));

    if (fortunes == NULL) {
        perror("Calloc failed");
        return EXIT_FAILURE;
    }

    // Initialize fortune strings
    fortune_strings[0] = "The future is bright!";
    fortune_strings[1] = "Prepare for good fortune!";
    fortune_strings[2] = "The stars align in your favor!";
    fortune_strings[3] = "Your future is promising!";
    fortune_strings[4] = "Luck is on your side!";

    // Initialize fortune numbers
    for (num = 0; num < NUM_FORTUNES; num++) {
        fortunes[num] = num;
    }

    // Shuffle fortune numbers
    for (num = NUM_FORTUNES; num > 1; num--) {
        index = rand() % num;
        if (index == num - 1) {
            num++;
            continue;
        }

        int temp = fortunes[num - 1];
        fortunes[num - 1] = fortunes[index];
        fortunes[index] = temp;
    }

    // Display fortune
    index = fortunes[0];
    printf("%s\n", fortune_strings[index]);

    free(fortunes);

    return EXIT_SUCCESS;
}