//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void shift(char *string) {
    int length = strlen(string);
    for(int i=0; i<length; i++) {
        if(isalpha(string[i])) {
            if(isupper(string[i])) {
                string[i] = tolower(string[i]);
            }
            else {
                string[i] = toupper(string[i]);
            }
        }
    }
}

void morse(char *string) {
    int length = strlen(string);
    for(int i=0; i<length; i++) {
        if(isalpha(string[i])) {
            if(isupper(string[i])) {
                printf(". ");
            }
            else {
                printf("- ");
            }
        }
        else {
            printf(" ");
        }
    }
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter text to convert to Morse code: ");
    fgets(input, MAX_LENGTH, stdin);

    shift(input);
    printf("Shifted text: %s\n", input);

    morse(input);
    printf("\nMorse code: ");
    for(int i=0; i<strlen(input); i++) {
        if(isalpha(input[i])) {
            if(isupper(input[i])) {
                printf(". ");
            }
            else {
                printf("- ");
            }
        }
        else {
            printf(" ");
        }
    }

    return 0;
}