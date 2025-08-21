//MISTRAL-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MORSE_LENGTH 26
#define SHORT_SIGNAL "·--"
#define LONG_SIGNAL "−−−−"
#define DOT_DASH_SEPARATOR "--"
#define WORD_SEPARATOR "   "

char morseCode[MORSE_LENGTH][3] = {
    { 'A', '·--' }, { 'B', '−·--' }, { 'C', '−−·--' }, { 'D', '−−−·' },
    { 'E', '···' },   { 'F', '··--····' }, { 'G', '−−−··' }, { 'H', '······' },
    { 'I', '····' },  { 'J', '··–−–··' }, { 'K', '−−·−·' }, { 'L', '···–' },
    { 'M', '−−···' }, { 'N', '······' }, { 'O', '−−−−' }, { 'P', '·--····' },
    { 'Q', '−−−–−·' }, { 'R', '·--··' },   { 'S', '·····' }, { 'T', '−' },
    { 'U', '······' }, { 'V', '···–−−' }, { 'W', '·--···' }, { 'X', '−−····' },
    { 'Y', '−−−−−·' }, { 'Z', '−−−···' }, { ' ', '···········' }
};

int main(int argc, char *argv[]) {
    int i, j;
    int len, morseCodeLength;
    char text[100];

    if (argc < 2) {
        printf("Usage: %s <text>\n", argv[0]);
        return 1;
    }

    strcpy(text, argv[1]);

    len = strlen(text);

    for (i = 0; i < len; i++) {
        for (j = 0; j < MORSE_LENGTH; j++) {
            if (morseCode[j][0] == text[i]) {
                printf("%s ", morseCode[j][1]);
                morseCodeLength = strlen(morseCode[j][1]);
                if (morseCodeLength % 3 == 1) {
                    putchar(' ');
                }
                if (i != len - 1) {
                    printf("%s ", WORD_SEPARATOR);
                }
                break;
            }
        }
    }

    putchar('\n');

    return 0;
}