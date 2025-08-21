//Falcon2-11B DATASET v1.0 Category: Text to Morse code conversion ; Style: expert-level
#include <stdio.h>
#include <string.h>

// Function to convert text to morse code
void textToMorse(char* text) {
    char morse[200];
    morse[0] = '\0'; // Initialize the morse code string to empty

    // Define the morse code characters
    char morseCode[26][10] = {
        ".-", "--.", "...", "..-.", "-.--", "--..", "....", "..---", "--.-", ".-..", "...", "-",
        "---", ".--.", "--.-", ".-..", "--", "-.", "---.", ".--.", "--..", ".-.", "...", "-.-",
        "--", "-..-"
    };

    // Loop through each character in the text
    for (int i = 0; text[i]!= '\0'; i++) {
        // Convert the character to its ASCII value
        int ascii = (int) text[i];

        // Check if the character is a letter or a digit
        if (ascii >= 65 && ascii <= 90) { // ASCII values for uppercase letters
            // Convert the letter to its morse code representation
            char morseCodeLetter = morseCode[ascii - 65][0];
            strcat(morse, morseCodeLetter);
        } else if (ascii >= 97 && ascii <= 122) { // ASCII values for lowercase letters
            // Convert the letter to its morse code representation
            char morseCodeLetter = morseCode[ascii - 97][0];
            strcat(morse, morseCodeLetter);
        } else if (ascii >= 48 && ascii <= 57) { // ASCII values for digits
            // Convert the digit to its morse code representation
            char morseCodeDigit = morseCode[ascii - 48][0];
            strcat(morse, morseCodeDigit);
        }
    }

    // Print the morse code representation of the text
    printf("%s\n", morse);
}

int main() {
    char text[200];
    printf("Enter a text to convert to morse code: ");
    fgets(text, sizeof(text), stdin); // Read the input text from the user

    // Convert the text to morse code
    textToMorse(text);

    return 0;
}