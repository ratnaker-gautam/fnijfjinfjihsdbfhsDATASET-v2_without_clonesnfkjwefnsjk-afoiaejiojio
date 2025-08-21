//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_INPUT_LENGTH 256
#define ASCII_HEIGHT 5

char *asciiArt[ASCII_HEIGHT] = {
    " .--.   .--.   .-.   .--.  .--.  .--.  .--. ",
    "/ .-._\\ / .-._\\ | |   | .-._| .-._| .-._| .-._\\",
    "| |     | |    | |   | |  | |  | |  | |  | |   ",
    "| |      \\ `--. | |   | `--._| |  | `--. | `--.\\",
    " `--'    `---' `-'    `---' `--'  `---' `---' "
};

void *generateAsciiArt(void *input) {
    char *text = (char *)input;
    sleep(1); // Simulate long processing

    printf("\nASCII Art:\n");
    for (int i = 0; i < ASCII_HEIGHT; i++) {
        for (int j = 0; j < strlen(text); j++) {
            char currentChar = text[j];

            if (currentChar >= 'A' && currentChar <= 'Z') {
                // Map A-Z to the corresponding ASCII Art line
                printf("%s", asciiArt[i]);
            } else if (currentChar >= 'a' && currentChar <= 'z') {
                // Map a-z to the corresponding ASCII Art line
                printf("%s", asciiArt[i]);
            } else if (currentChar == ' ') {
                printf("       "); // Space for better formatting
            } else {
                // Handle unsupported characters
                printf(" ? "); // Placeholder for unsupported characters
            }
        }
        printf("\n");
    }
    return NULL;
}

int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Enter text to convert to ASCII art (Max %d characters): ", MAX_INPUT_LENGTH - 1);
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from the input if exists
    input[strcspn(input, "\n")] = 0;

    pthread_t thread;
    pthread_create(&thread, NULL, generateAsciiArt, (void *)input);

    // Main thread functionality (if needed)
    printf("Generating ASCII art in the background...\n");

    // Wait for the thread to finish
    pthread_join(thread, NULL);

    return 0;
}