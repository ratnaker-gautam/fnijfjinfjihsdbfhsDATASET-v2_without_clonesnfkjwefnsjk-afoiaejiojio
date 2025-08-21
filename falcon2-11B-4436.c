//Falcon2-11B DATASET v1.0 Category: Text to Morse code conversion ; Style: retro
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define DOT ".- "
#define DASH "-... "
#define SPACE " "
#define DOT_DASH ".- "

int main() {
    char text[100];
    int i = 0;
    int len = 0;
    int dot_dash_len = 0;
    int dash_len = 0;
    int space_len = 0;
    char morse_code[100];
    
    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    
    len = strlen(text);
    for (i = 0; i < len; i++) {
        if (isupper(text[i])) {
            morse_code[i] = DOT_DASH;
        } else if (islower(text[i])) {
            morse_code[i] = DASH;
        } else if (isspace(text[i])) {
            morse_code[i] = SPACE;
        } else {
            morse_code[i] = DOT;
        }
    }
    
    morse_code[i] = '\0';
    
    printf("\nMorse code: ");
    for (i = 0; i < strlen(morse_code); i++) {
        if (morse_code[i] == DOT) {
            printf("%s", DOT);
        } else if (morse_code[i] == DASH) {
            printf("%s", DASH);
        } else if (morse_code[i] == SPACE) {
            printf("%s", SPACE);
        } else {
            printf("%s", DOT_DASH);
        }
    }
    
    return 0;
}