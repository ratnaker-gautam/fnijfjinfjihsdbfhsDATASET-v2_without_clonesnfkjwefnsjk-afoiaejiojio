//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

// Define the list of words to be typed
char words[MAX_WORDS][MAX_WORD_LENGTH] = {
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
    int numWords = sizeof(words) / sizeof(words[0]);
    int correctWords = 0;
    int incorrectWords = 0;
    int totalWords = 0;
    int currentWord = 0;
    char input[MAX_WORD_LENGTH];
    int i;
    char *output;
    int length;
    int startTime, endTime;
    double elapsedTime;
    double wpm;

    srand(time(NULL));
    currentWord = rand() % numWords;

    printf("Welcome to the Typing Speed Test!\n\n");
    printf("You will be typing %d words.\n", numWords);
    printf("Press ENTER to begin...\n");
    scanf("%*s");

    startTime = clock();

    while (currentWord < numWords) {
        totalWords++;
        output = words[currentWord];
        length = strlen(output);
        printf("%s", output);
        fflush(stdout);

        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(output, input) == 0) {
            correctWords++;
        } else {
            incorrectWords++;
        }

        currentWord++;
        if (currentWord >= numWords) {
            currentWord = 0;
        }

        if (totalWords % 10 == 0) {
            printf("\n\nYou have typed %d words so far.\n", totalWords);
        }
    }

    endTime = clock();
    elapsedTime = (double)(endTime - startTime) / CLOCKS_PER_SEC;
    wpm = (double)totalWords / elapsedTime;

    printf("\n\nTest complete!\n");
    printf("You typed %d words correctly and %d words incorrectly.\n", correctWords, incorrectWords);
    printf("Your typing speed is %.2f WPM.\n", wpm);

    return 0;
}