//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ALIEN_ALPHABET_SIZE 26
#define HUMAN_ALPHABET_SIZE 26

char alienAlphabet[ALIEN_ALPHABET_SIZE] = {'$', '&', '*', '%', '^', '#', '@', '!', '(', ')', '_', '+', '=', '-', '[', ']', '{', '}', '|', '\\', ';', ':', '<', '>', ','};
char humanAlphabet[HUMAN_ALPHABET_SIZE] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};

int getIndex(char c) {
    for (int i = 0; i < HUMAN_ALPHABET_SIZE; i++) {
        if (tolower(humanAlphabet[i]) == tolower(c)) {
            return i;
        }
    }
    return -1;
}

void translate(char *alienText, char *humanText, int size) {
    for (int i = 0; i < size; i++) {
        int index = getIndex(alienText[i]);
        if (index == -1) {
            humanText[i] = '?';
        } else {
            humanText[i] = alienAlphabet[index];
        }
    }
    humanText[size] = '\0';
}

int main() {
    char alienMessage[100];
    char humanMessage[100];

    printf("Enter alien message: ");
    fgets(alienMessage, sizeof(alienMessage), stdin);

    // Remove newline character from fgets
    size_t len = strlen(alienMessage);
    if (len > 0 && alienMessage[len - 1] == '\n') {
        alienMessage[len - 1] = '\0';
    }

    int size = strlen(alienMessage);

    translate(alienMessage, humanMessage, size);

    printf("Alien message: %s\n", alienMessage);
    printf("Human message: %s\n", humanMessage);

    return 0;
}