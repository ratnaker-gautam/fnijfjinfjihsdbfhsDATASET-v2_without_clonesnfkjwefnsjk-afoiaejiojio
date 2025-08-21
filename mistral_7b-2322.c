//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define ALPHABET_SIZE 26
#define MATRIX_SIZE 3
#define MAX_INPUT_SIZE 100

typedef struct {
    int matrix[MATRIX_SIZE][MATRIX_SIZE];
} CharacterMatrix;

void initializeMatrices(CharacterMatrix alienMatrices[ALPHABET_SIZE]);
int getIndex(char c);
void printCharacter(char c, CharacterMatrix alienMatrices[ALPHABET_SIZE]);
void translateString(char *input, CharacterMatrix alienMatrices[ALPHABET_SIZE]);

int main() {
    CharacterMatrix alienMatrices[ALPHABET_SIZE];
    initializeMatrices(alienMatrices);

    char input[MAX_INPUT_SIZE];
    printf("Enter the string to translate: ");
    scanf("%s", input);

    translateString(input, alienMatrices);

    return 0;
}

void initializeMatrices(CharacterMatrix alienMatrices[ALPHABET_SIZE]) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            for (int k = 0; k < MATRIX_SIZE; k++) {
                alienMatrices[i].matrix[j][k] = rand() % 10 + 1;
            }
        }
    }
}

int getIndex(char c) {
    return isalpha(c) ? tolower(c) - 'a' : -1;
}

void printCharacter(char c, CharacterMatrix alienMatrices[ALPHABET_SIZE]) {
    int index = getIndex(c);
    if (index >= 0) {
        for (int i = 0; i < MATRIX_SIZE; i++) {
            for (int j = 0; j < MATRIX_SIZE; j++) {
                printf("%d ", alienMatrices[index].matrix[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("Invalid character.\n");
    }
}

void translateString(char *input, CharacterMatrix alienMatrices[ALPHABET_SIZE]) {
    for (int i = 0; i < strlen(input); i++) {
        printCharacter(input[i], alienMatrices);
    }
}