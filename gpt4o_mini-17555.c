//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_INPUT_LENGTH 256
#define MAX_MORSE_LENGTH 512

// Morse code mapping
const char *morseCode[] = {
    ".-",    // A
    "-...",  // B
    "-.-.",  // C
    "-..",   // D
    ".",     // E
    "..-.",  // F
    "--.",   // G
    "....",  // H
    "..",    // I
    ".---",  // J
    "-.-",   // K
    ".-..",  // L
    "--",    // M
    "-.",    // N
    "---",   // O
    ".--.",  // P
    "--.-",  // Q
    ".-.",   // R
    "...",   // S
    "-",     // T
    "..-",   // U
    "...-",  // V
    ".--",   // W
    "-..-",  // X
    "-.--",  // Y
    "--.."   // Z
};

void *convertToMorse(void *arg) {
    char *input = (char *)arg;
    char morseOutput[MAX_MORSE_LENGTH] = "";
    char temp[10];
    
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] >= 'A' && input[i] <= 'Z') {
            strcat(morseOutput, morseCode[input[i] - 'A']);
        } else if (input[i] >= 'a' && input[i] <= 'z') {
            strcat(morseOutput, morseCode[input[i] - 'a']);
        } else if (input[i] == ' ') {
            strcat(morseOutput, " / ");  // Separate words with slashes
        }
        strcat(morseOutput, " "); // Space between letters
    }

    printf("Input: %s\nMorse Code: %s\n", input, morseOutput);
    return NULL;
}

void *getUserInput(void *arg) {
    char input[MAX_INPUT_LENGTH];
    while (1) {
        printf("Enter a string to convert (or type 'exit' to quit): ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the trailing newline

        if (strcmp(input, "exit") == 0) {
            printf("Exiting program.\n");
            pthread_exit(NULL);
        }

        pthread_t convertThread;
        // Create a new thread for the conversion
        if (pthread_create(&convertThread, NULL, convertToMorse, (void *)strdup(input)) != 0) {
            fprintf(stderr, "Error creating thread.\n");
            continue;
        }
        // Detach the thread to avoid memory leaks
        pthread_detach(convertThread);
    }
}

int main() {
    pthread_t inputThread;

    // Create a thread to get user input
    if (pthread_create(&inputThread, NULL, getUserInput, NULL) != 0) {
        fprintf(stderr, "Error creating input thread.\n");
        return EXIT_FAILURE;
    }

    // Wait for the input thread to finish (but in reality it never will until "exit" is typed)
    pthread_join(inputThread, NULL);
    return EXIT_SUCCESS;
}