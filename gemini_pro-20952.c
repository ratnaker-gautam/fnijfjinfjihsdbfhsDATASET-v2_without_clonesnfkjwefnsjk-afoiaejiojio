//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef enum {
    NONE,
    START,
    STOP,
    QUIT
} Mode;

int main() {
    char target[] = "Typing speed test";
    char input[100];
    int key, len = strlen(target);
    int start, elapsed, speed, wpm;

    printf("Welcome to the Typing Speed Test!\n");
    printf("Type the following sentence:\n");
    printf("%s\n", target);

    Mode mode = NONE;
    while (mode != QUIT) {
        printf("\nPress 's' to start, 'q' to quit, or any other key to continue: ");
        key = getchar();
        getchar();  // Discard any remaining newline character

        switch (key) {
            case 's':
                mode = START;
                break;
            case 'q':
                mode = QUIT;
                break;
            default:
                mode = NONE;
                break;
        }
    }

    if (mode == QUIT) {
        printf("Goodbye!\n");
        return 0;
    }

    printf("Press any key to stop typing: ");
    key = getchar();
    getchar();  // Discard any remaining newline character

    time(&start);  // Start the timer

    printf("Start typing now!\n");
    gets(input);

    time(&elapsed);  // Stop the timer

    elapsed -= start;

    if (elapsed == 0) {
        speed = 0;
    } else {
        speed = len / elapsed * 60;
    }

    wpm = speed / 5;

    printf("\nYou typed: %s\n", input);
    printf("Your typing speed is %d characters per minute (CPM)\n", speed);
    printf("Your typing speed is %d words per minute (WPM)\n", wpm);

    return 0;
}