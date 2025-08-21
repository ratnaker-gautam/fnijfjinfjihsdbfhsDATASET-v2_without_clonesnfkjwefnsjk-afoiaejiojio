//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_WORDS 10
#define MAX_LENGTH 15
#define TIME_LIMIT 30

void generateRandomWords(char words[MAX_WORDS][MAX_LENGTH]) {
    const char *wordList[] = {
        "giraffe", "fracture", "moonlight", "serendipity",
        "paradox", "whimsical", "dreamscape", "zeitgeist",
        "labyrinth", "ethereal"
    };
    
    for (int i = 0; i < MAX_WORDS; i++) {
        int index = rand() % (sizeof(wordList) / sizeof(wordList[0]));
        strcpy(words[i], wordList[index]);
    }
}

void printWords(char words[MAX_WORDS][MAX_LENGTH]) {
    printf("Type the following words as quickly as you can:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (i == MAX_WORDS - 1) {
            printf("%s.\n", words[i]);
        } else {
            printf("%s, ", words[i]);
        }
    }
    printf("Ready? Set? Go!\n** Begin typing below! **\n");
}

int main() {
    srand(time(NULL));
    char words[MAX_WORDS][MAX_LENGTH];
    generateRandomWords(words);

    time_t startTime = time(NULL);
    printWords(words);
    
    char input[200];
    int elapsedTime = 0;

    // Start typing input from the user
    while (elapsedTime < TIME_LIMIT) {
        if (fgets(input, sizeof(input), stdin) != NULL) {
            // Evaluate user input
            if (strcmp(input, "exit\n") == 0) {
                printf("You exited early. Thank you for playing!\n");
                return 0;
            }

            // Remove newline character if present
            input[strcspn(input, "\n")] = 0;

            int correctWords = 0;
            for (int i = 0; i < MAX_WORDS; i++) {
                if (strncmp(input, words[i], strlen(words[i])) == 0) {
                    correctWords++;
                }
            }

            printf("You typed %d words correctly in %d seconds!\n", correctWords, elapsedTime);
            elapsedTime = time(NULL) - startTime;
            if (elapsedTime >= TIME_LIMIT) {
                printf("Time is up! You typed %d words correctly.\n", correctWords);
            } else {
                printf("Keep going! You're at %d seconds!\n", elapsedTime);
            }
        }
    }

    printf("Time is up! Thank you for participating in this surreal typing speed test.\n");

    // Fluctuate your reading of the world around
    printf("And now, you may find a puff of dandelion floating above,\n");
    printf("To a realm beyond this simulation, where words breathe and dance.\n");
    printf("May your fingers whisper to the void as you find your rhythm.\n");
    printf("The clock may tick, but the universe is timeless and swift.\n");

    return 0;
}