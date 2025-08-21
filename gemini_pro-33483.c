//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *letter;
    const char *morse;
} LetterMorse;

const LetterMorse letters[] = {
    {"A", ".-"}, {"B", "-..."}, {"C", "-.-."}, {"D", "-.."}, {"E", "."},
    {"F", "..-."}, {"G", "--."}, {"H", "...."}, {"I", ".."}, {"J", ".---"},
    {"K", "-.-"}, {"L", ".-.."}, {"M", "--"}, {"N", "-."}, {"O", "---"},
    {"P", ".--."}, {"Q", "--.-"}, {"R", ".-."}, {"S", "..."}, {"T", "-"},
    {"U", "..-"}, {"V", "...-"}, {"W", ".--"}, {"X", "-..-"}, {"Y", "-.--"},
    {"Z", "--.."}, {"0", "-----"}, {"1", ".----"}, {"2", "..---"}, {"3", "...--"},
    {"4", "....-"}, {"5", "....."}, {"6", "-...."}, {"7", "--..."}, {"8", "---.."}, {"9", "----."},
    {" ", " "}
};

int main(void) {
    char text[100];
    char morse[1000];

    printf("Enter a text to convert to Morse code: ");
    fgets(text, sizeof(text), stdin);

    int i, j;
    char *p = text;
    char *q = morse;

    while (*p) {
        for (i = 0; i < sizeof(letters) / sizeof(LetterMorse); i++) {
            if (*p == letters[i].letter[0]) {
                strcpy(q, letters[i].morse);
                q += strlen(letters[i].morse);
                *q++ = ' ';
                break;
            }
        }

        p++;
    }

    *q = '\0';

    printf("Morse code: %s\n", morse);

    return 0;
}