//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

// Morse Code representation for letters A-Z and digits 0-9
char* morse_code[] = {
    ".-",   "-...", "-.-.", "-..",  ".",    "..-.", "--.",  "....", 
    "..",   ".---", "-.-",  ".-..", "--",   "-.",   "---",  ".--.", 
    "--.-", ".-.",  "...",  "-",    "..-",   "...-",  ".--",  "-..-",
    "-.--", "--..", "-----", ".----", "..---", "...--", "....-", "---..", "----."
};

// Function to convert text to Morse code
void text_to_morse(const char* text, char* morse) {
    char* p = morse;
    for (int i = 0; i < strlen(text); i++) {
        char ch = text[i];
        if (ch >= 'A' && ch <= 'Z') {
            p += sprintf(p, "%s ", morse_code[ch - 'A']);
        } else if (ch >= 'a' && ch <= 'z') {
            p += sprintf(p, "%s ", morse_code[ch - 'a']);
        } else if (ch >= '0' && ch <= '9') {
            p += sprintf(p, "%s ", morse_code[ch - '0' + 26]);
        } else if (ch == ' ') {
            p += sprintf(p, "/ ");  // Use "/" to represent a space
        }
    }
}

// Main function: The tale begins here
int main() {
    char text[MAX_LENGTH];
    char morse[MAX_LENGTH * 3] = "";  // Morse can be longer than the text

    printf("Romeo: What light through yonder window breaks?\n");
    printf("Juliet: O Romeo, Romeo! Wherefore art thou Romeo?\n");

    printf("Enter the text to be converted to Morse Code: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = 0;  // Remove the newline character

    // Convert to uppercase to match Morse code
    for (int i = 0; text[i]; i++) {
        text[i] = toupper(text[i]);
    }

    text_to_morse(text, morse);

    // The revelation of Morse
    printf("In the hush of the night, here lies your message in Morse Code:\n");
    printf("%s\n", morse);

    printf("Juliet: Romeo, your words like stars do shine through the shadows of night.\n");
    printf("Romeo: Let this Morse be a beacon of love, transcending time and space.\n");

    return 0;
}