//Falcon2-11B DATASET v1.0 Category: Alien Language Translator ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

void alien_translation(char* text) {
    int i;
    char c;
    char translation[MAX_LEN];
    
    for (i = 0; i < strlen(text); i++) {
        c = text[i];
        if (isalpha(c)) {
            switch (c) {
                case 'A': c = 'U'; break;
                case 'B': c = 'V'; break;
                case 'C': c = 'W'; break;
                case 'D': c = 'X'; break;
                case 'E': c = 'Y'; break;
                case 'F': c = 'Z'; break;
                case 'G': c = 'V'; break;
                case 'H': c = 'W'; break;
                case 'I': c = 'X'; break;
                case 'J': c = 'Y'; break;
                case 'K': c = 'Z'; break;
                case 'L': c = 'W'; break;
                case 'M': c = 'X'; break;
                case 'N': c = 'Y'; break;
                case 'O': c = 'Z'; break;
                case 'P': c = 'V'; break;
                case 'Q': c = 'W'; break;
                case 'R': c = 'X'; break;
                case 'S': c = 'Y'; break;
                case 'T': c = 'Z'; break;
                case 'U': c = 'V'; break;
                case 'V': c = 'W'; break;
                case 'W': c = 'X'; break;
                case 'X': c = 'Y'; break;
                case 'Y': c = 'Z'; break;
                case 'Z': c = 'V'; break;
                default: break;
            }
        }
        translation[i] = c;
    }
    printf("%s", translation);
}

int main() {
    char text[MAX_LEN];
    printf("Enter the text: ");
    fgets(text, sizeof(text), stdin);
    
    alien_translation(text);
    
    return 0;
}