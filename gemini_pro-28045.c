//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// A tale from the scrolls of yore
const char *scrolls[] = {
    "In days of yore, when knights were bold,",
    "And ladies fair, with locks of gold,",
    "There lived a king, a warrior true,",
    "Whose name was known to all, both old and new.",
    "His castle stood upon a hill so high,",
    "That from its towers, one could see the sky.",
    "And all around, the land was green,",
    "With fields of corn and pastures seen."
};

int main() {
    // Welcome the traveler
    printf("Greetings, brave soul! Thou art about to embark upon a typing test of great renown.\n\n");

    // Display the scrolls
    printf("Behold, the scrolls of ancient lore thou shalt transcribe:\n");
    for (int i = 0; i < sizeof(scrolls) / sizeof(scrolls[0]); i++) {
        printf("%d. %s\n", i + 1, scrolls[i]);
    }

    // Initialize variables
    int scrollIndex;
    char input[1024];
    double startTime, endTime, elapsedTime;
    int correctWords, totalWords, errors;

    // Get the scroll index from the user
    printf("\nWhich scroll wouldst thou transcribe, fair scribe? (Enter number): ");
    scanf("%d", &scrollIndex);

    // Validate the scroll index
    if (scrollIndex < 1 || scrollIndex > sizeof(scrolls) / sizeof(scrolls[0])) {
        printf("Scribe, thou hast chosen a scroll that does not exist! Choose wisely.\n");
        return 1;
    }

    // Get the start time
    startTime = time(NULL);

    // Prompt the user to transcribe the scroll
    printf("\nNow, scribe, let thy fingers dance upon the keyboard and transcribe the scroll.\n");
    printf("When thou art finished, press Enter to submit thy work.\n\n");
    printf("%s\n", scrolls[scrollIndex - 1]);

    // Get the input from the user
    fgets(input, sizeof(input), stdin);

    // Get the end time
    endTime = time(NULL);

    // Calculate the elapsed time
    elapsedTime = endTime - startTime;

    // Count the words in the scroll
    totalWords = 0;
    char *token = strtok(scrolls[scrollIndex - 1], " ");
    while (token != NULL) {
        totalWords++;
        token = strtok(NULL, " ");
    }

    // Count the correct words
    correctWords = 0;
    token = strtok(input, " ");
    while (token != NULL) {
        if (strcmp(token, scrolls[scrollIndex - 1]) == 0) {
            correctWords++;
        }
        token = strtok(NULL, " ");
    }

    // Count the errors
    errors = totalWords - correctWords;

    // Display the results
    printf("\nThy typing test is complete, fair scribe!\n");
    printf("Thou hast transcribed %d words in %.2f seconds.\n", totalWords, elapsedTime);
    printf("Thy accuracy is %.2f%%, with %d errors.\n\n", (double)correctWords / totalWords * 100, errors);

    // Farewell the traveler
    printf("May thy fingers ever guide thee well, brave scribe! Farewell.\n");

    return 0;
}