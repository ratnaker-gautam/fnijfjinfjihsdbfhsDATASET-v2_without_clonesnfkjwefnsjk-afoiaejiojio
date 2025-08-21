//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

// Morse Code Dictionary
const char *morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..",
};

// Function to get Morse code for a single character
const char* charToMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morseCode[c - 'A'];
    } else if (c >= 'a' && c <= 'z') {
        return morseCode[c - 'a'];
    } else if (c == ' ') {
        return " ";
    } else {
        return ""; // Untranslatable character
    }
}

// Structure to hold data for the thread
typedef struct {
    char *text;
    char *morseResult;
} ThreadData;

// Function to convert text to Morse code
void* convertToMorse(void* arg) {
    ThreadData *data = (ThreadData*)arg;
    char *result = malloc(1024); // Allocate memory for result
    if (result == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        pthread_exit(NULL);
    }

    result[0] = '\0'; // Initialize result string
    for (size_t i = 0; i < strlen(data->text); i++) {
        const char *morseChar = charToMorse(data->text[i]);
        if (*morseChar) { // Only append if it's a valid Morse code
            strcat(result, morseChar);
            strcat(result, " "); // Add space between Morse characters
        }
    }

    data->morseResult = result;
    pthread_exit(NULL);
}

int main() {
    char inputText[256];
    printf("Enter text to convert to Morse code (maximum 255 characters): ");
    fgets(inputText, sizeof(inputText), stdin);
    
    // Remove newline character from input
    size_t len = strlen(inputText);
    if (len > 0 && inputText[len-1] == '\n') {
        inputText[len-1] = '\0';
    }

    pthread_t thread;
    ThreadData data;
    data.text = inputText;
    data.morseResult = NULL;

    // Create a new thread to perform the conversion
    if (pthread_create(&thread, NULL, convertToMorse, (void*)&data)) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }

    // Main loop while thread is running
    while (pthread_kill(thread, 0) == 0) {
        printf("Converting...\n");
        sleep(1); // Simulating other processing
    }

    // Wait for the thread to finish
    pthread_join(thread, NULL);

    // Display the Morse result
    if (data.morseResult != NULL) {
        printf("Morse Code: %s\n", data.morseResult);
        free(data.morseResult); // Free allocated memory
    } else {
        printf("No Morse code generated.\n");
    }

    return 0;
}