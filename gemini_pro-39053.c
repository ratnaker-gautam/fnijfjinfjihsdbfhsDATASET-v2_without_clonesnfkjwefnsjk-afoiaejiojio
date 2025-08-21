//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

// Morse code characters
const char *morse_codes[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..", ".----", "..---", "...--",
    "....-", ".....", "-....", "--...", "---..", "----.", "-----"
};

// Text to Morse code conversion function
char *text_to_morse(const char *text) {
    int i, len = strlen(text);
    char *morse = malloc(len * 5 + 1); // Each character can take up to 5 characters in Morse code
    int pos = 0;

    for (i = 0; i < len; i++) {
        char c = text[i];

        if (c >= 'a' && c <= 'z') {
            c = c - 'a' + 'A'; // Convert to uppercase
        }

        if (c >= 'A' && c <= 'Z') {
            int index = c - 'A';
            strcpy(morse + pos, morse_codes[index]);
            pos += strlen(morse_codes[index]);
        } else if (c == ' ') {
            morse[pos++] = ' ';
        }
    }

    morse[pos] = '\0';
    return morse;
}

// Morse code to text conversion function
char *morse_to_text(const char *morse) {
    int i, len = strlen(morse);
    char *text = malloc(len + 1); // Each Morse code character is represented by 1-5 characters
    int pos = 0;

    for (i = 0; i < len; i++) {
        char c = morse[i];

        if (c == ' ') {
            text[pos++] = ' ';
            continue;
        }

        int j;
        for (j = 0; j < 36; j++) {
            if (strcmp(morse_codes[j], morse + i) == 0) {
                text[pos++] = j + 'A'; // Convert to uppercase
                i += strlen(morse_codes[j]) - 1;
                break;
            }
        }
    }

    text[pos] = '\0';
    return text;
}

int main() {
    // Post-apocalyptic dialogue
    printf("Transmission received from the survivor outpost:\n");
    printf(".... . .-.. .--. --- ..- .-.. -- .- --. .-.. -.. --- -. --- -- .-.. --.. --- .-. ... - .- .-.. .--. --- ..- .-.. -- .- --. .-.. -.. --- -. --- -- .-.. --.. --- .-. ... - .- .-.. .--. --- ..- .-.. -- .- --. .-.. -.. --- -. --- -- .-.. --.. --- .-. ... - .-.-.-\n");

    // Convert Morse code to text
    char *text = morse_to_text(".... . .-.. .--. --- ..- .-.. -- .- --. .-.. -.. --- -. --- -- .-.. --.. --- .-. ... - .- .-.. .--. --- ..- .-.. -- .- --. .-.. -.. --- -. --- -- .-.. --.. --- .-. ... - .-.-.-");
    printf("Decoded message:\n%s\n", text);

    // Convert text to Morse code
    char *morse = text_to_morse("Survivors, beware. The Dead are roaming the streets. Seek shelter immediately.");
    printf("Transmitting response:\n%s\n", morse);

    return 0;
}