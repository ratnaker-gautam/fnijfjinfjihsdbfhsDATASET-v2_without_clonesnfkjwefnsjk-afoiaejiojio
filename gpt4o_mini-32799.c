//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

#define MAX_COUNT 100
#define MAX_STRING_LENGTH 1000

// Declarations of the loving characters
char *romeo = "Romeo, the eternal lover";
char *juliet = "Juliet, the radiant heart";

// Morse code mapping
char *morse_code[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.",
    "--.", "....", "..", ".---", "-.-", ".-..",
    "--", "-.", "---", ".--.", "--.-", ".-.",
    "...", "-", "..-", "...-", ".--", "-..-",
    "-.--", "--..", " "
};

// Function to convert a letter into Morse Code
char* letter_to_morse(char letter) {
    if (letter >= 'A' && letter <= 'Z') {
        return morse_code[letter - 'A'];
    } else if (letter >= 'a' && letter <= 'z') {
        return morse_code[letter - 'a'];
    } else if (letter == ' ') {
        return morse_code[26]; // index 26 for space
    }
    return "";
}

// The tragic scene where they forever connect through code
void morse_conversion(char *input) {
    char result[MAX_STRING_LENGTH] = "";
    size_t len = strlen(input);
    
    for (size_t i = 0; i < len; i++) {
        // Translates to Morse, one character at a time
        char *morse_char = letter_to_morse(input[i]);
        strcat(result, morse_char);
        strcat(result, " ");  // Adding space to enhance the melody
    }
    
    printf("Alas! The message of love in Morse Code is:\n%s\n", result);
}

// In the midst of their love, to demonstrate the conversion
int main() {
    char message[MAX_STRING_LENGTH];
    
    printf("Please enter thy heartfelt message, dear lover:\n");
    fgets(message, sizeof(message), stdin);
    
    // Remove newline character if present
    message[strcspn(message, "\n")] = 0;
    
    // They embraced the art of conversion
    printf("%s whispers softly to %s in the air...\n", romeo, juliet);
    morse_conversion(message);
    
    // Their love transcends codes, forever flickering like Morse
    printf("Thus ends our tale of love expressed...\n");
    
    return 0;
}