//Falcon2-11B DATASET v1.0 Category: Text to Morse code conversion ; Style: random
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void morse(char c) {
    if (c == '.' || c == '-') {
        printf(" ");
    } else if (isalpha(c)) {
        switch (c) {
            case 'A':
                printf(".-");
                break;
            case 'B':
                printf("-...");
                break;
            case 'C':
                printf("-.-.");
                break;
            case 'D':
                printf("-..");
                break;
            case 'E':
                printf(".");
                break;
            case 'F':
                printf("..-.");
                break;
            case 'G':
                printf("--.");
                break;
            case 'H':
                printf("....");
                break;
            case 'I':
                printf("..");
                break;
            case 'J':
                printf(".---");
                break;
            case 'K':
                printf("-.-");
                break;
            case 'L':
                printf(".-..");
                break;
            case 'M':
                printf("--");
                break;
            case 'N':
                printf("-.");
                break;
            case 'O':
                printf("---");
                break;
            case 'P':
                printf(".--.");
                break;
            case 'Q':
                printf("--.-");
                break;
            case 'R':
                printf(".-.");
                break;
            case 'S':
                printf("...");
                break;
            case 'T':
                printf("-");
                break;
            case 'U':
                printf("..-");
                break;
            case 'V':
                printf("...-");
                break;
            case 'W':
                printf(".--");
                break;
            case 'X':
                printf("-..-");
                break;
            case 'Y':
                printf("-.--");
                break;
            case 'Z':
                printf("--..");
                break;
            default:
                printf(" ");
                break;
        }
    } else {
        printf(" ");
    }
}

int main() {
    char text[100];
    printf("Enter a text: ");
    fgets(text, sizeof(text), stdin);
    char *c = text;
    while (*c!= '\0') {
        morse(*c);
        c++;
    }
    printf("\n");
    return 0;
}