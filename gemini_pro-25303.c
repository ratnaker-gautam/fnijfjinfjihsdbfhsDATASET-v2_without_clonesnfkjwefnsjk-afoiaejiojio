//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

// Morse code table
char *morse_codes[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..", ".----", "..---", "...--",
    "....-", ".....", "-....", "--...", "---..", "----.", "-----"
};

// Thread function to convert a character to Morse code
void *convert_char_to_morse(void *arg) {
    char character = *(char *)arg;
    int index = character - 'A';
    char *morse_code = morse_codes[index];

    printf("%s ", morse_code);

    return NULL;
}

int main() {
    // Get the input text
    char text[101];
    printf("Enter the text to convert to Morse code: ");
    fgets(text, sizeof(text), stdin);

    // Create a thread pool
    pthread_t threads[strlen(text)];
    int thread_count = 0;

    // Create a thread for each character in the text
    for (int i = 0; i < strlen(text); i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            pthread_create(&threads[thread_count++], NULL, convert_char_to_morse, &text[i]);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\n");

    return 0;
}