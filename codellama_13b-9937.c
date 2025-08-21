//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: careful
/*
 * Text to Morse Code Conversion
 *
 * This program converts text to Morse code
 * using a careful style.
 */

#include <stdio.h>
#include <string.h>

// Function to convert text to Morse code
void text_to_morse(char *text) {
    char morse[100];
    int i, j;

    // Initialize the morse code string
    for (i = 0; i < 100; i++) {
        morse[i] = '\0';
    }

    // Iterate through each character in the text
    for (i = 0; text[i] != '\0'; i++) {
        // Check if the character is a letter or number
        if (text[i] >= 'A' && text[i] <= 'Z') {
            // Convert the letter to uppercase
            text[i] = text[i] - 'a' + 'A';
        } else if (text[i] >= 'a' && text[i] <= 'z') {
            // Convert the letter to uppercase
            text[i] = text[i] - 'a' + 'A';
        } else if (text[i] >= '0' && text[i] <= '9') {
            // Convert the number to the corresponding Morse code
            switch (text[i]) {
                case '0':
                    strcat(morse, "-----");
                    break;
                case '1':
                    strcat(morse, ".-");
                    break;
                case '2':
                    strcat(morse, "..-");
                    break;
                case '3':
                    strcat(morse, "...-");
                    break;
                case '4':
                    strcat(morse, "....-");
                    break;
                case '5':
                    strcat(morse, "..--");
                    break;
                case '6':
                    strcat(morse, "...-.");
                    break;
                case '7':
                    strcat(morse, "....-.");
                    break;
                case '8':
                    strcat(morse, ".....-");
                    break;
                case '9':
                    strcat(morse, "----.");
                    break;
            }
        }

        // Add a space between characters
        if (text[i] != '\0') {
            strcat(morse, " ");
        }
    }

    // Print the Morse code
    printf("Morse code: %s\n", morse);
}

int main() {
    char text[100];

    // Get the text from the user
    printf("Enter a text: ");
    fgets(text, 100, stdin);

    // Convert the text to Morse code
    text_to_morse(text);

    return 0;
}