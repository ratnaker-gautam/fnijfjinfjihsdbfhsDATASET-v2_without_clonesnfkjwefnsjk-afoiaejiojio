//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: funny
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_MORSE_LENGTH 2000

// Morse code dictionary
char *morse_dict[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....",
    "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.",
    "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-",
    "-.--", "--..", "-----"
};

int main(int argc, char *argv[]) {
    char text[MAX_TEXT_LENGTH];
    char morse[MAX_MORSE_LENGTH];
    int text_len, morse_len;
    char *ptr;
    int i;

    // Get input text
    printf("Enter some text to convert to Morse code: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);
    text_len = strlen(text);

    // Convert text to Morse code
    morse_len = 0;
    for (i = 0; i < text_len; i++) {
        if (isalpha(text[i]) || isdigit(text[i])) {
            ptr = strchr(morse_dict, text[i]);
            if (ptr!= NULL) {
                strcat(morse, ptr);
                morse_len += strlen(ptr);
            } else {
                strcat(morse, " ");
            }
        } else {
            strcat(morse, " ");
        }
    }

    // Add newline character to Morse code
    strcat(morse, "\n");
    morse_len++;

    // Output Morse code
    printf("Morse code: %s\n", morse);
    printf("Length of Morse code: %d\n", morse_len);

    return 0;
}