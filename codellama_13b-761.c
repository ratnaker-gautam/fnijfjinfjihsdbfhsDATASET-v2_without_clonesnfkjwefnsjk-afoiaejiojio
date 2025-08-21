//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: realistic
#include <stdio.h>
#include <string.h>

#define MAX_TEXT_LENGTH 100
#define MAX_MORSE_LENGTH 100

void text_to_morse(char* text, char* morse) {
    // Define the Morse code characters
    char morse_characters[27][10] = {
        ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."
    };

    // Define the text characters
    char text_characters[26] = {
        'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'
    };

    // Initialize the output string
    char morse_output[MAX_MORSE_LENGTH];
    morse_output[0] = '\0';

    // Iterate over the input text and convert each character to Morse code
    for (int i = 0; i < strlen(text); i++) {
        // Get the current character from the input text
        char c = text[i];

        // Find the index of the character in the text_characters array
        int index = -1;
        for (int j = 0; j < 26; j++) {
            if (c == text_characters[j]) {
                index = j;
                break;
            }
        }

        // If the character is found, add its Morse code to the output string
        if (index != -1) {
            strcat(morse_output, morse_characters[index]);
        }

        // Add a space between words
        if (i < strlen(text) - 1 && text[i + 1] == ' ') {
            strcat(morse_output, " ");
        }
    }

    // Set the output string to the converted Morse code
    strcpy(morse, morse_output);
}

int main() {
    // Define the input text
    char text[] = "HELLO WORLD";

    // Define the output Morse code
    char morse[MAX_MORSE_LENGTH];

    // Convert the input text to Morse code
    text_to_morse(text, morse);

    // Print the output Morse code
    printf("%s\n", morse);

    return 0;
}