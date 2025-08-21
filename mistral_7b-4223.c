//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: artistic
#include <stdio.h>
#include <string.h>

#define ART_SIZE 100
#define CHAR_SIZE 25

void createArt(char art[ART_SIZE][CHAR_SIZE]);
void printArt(char art[ART_SIZE][CHAR_SIZE]);

int main() {
    char myArt[ART_SIZE][CHAR_SIZE];

    createArt(myArt);
    printf("\nYour masterpiece:\n");
    printArt(myArt);

    return 0;
}

void createArt(char art[ART_SIZE][CHAR_SIZE]) {
    int i, j;
    char letter;

    for (i = 0; i < ART_SIZE; i++) {
        for (j = 0; j < CHAR_SIZE; j++) {
            letter = 'A' + rand() % 26;
            art[i][j] = letter;
        }
        art[i][CHAR_SIZE - 1] = '\0';

        if (i % 3 == 0) {
            art[i][0] = '\n';
        }
    }
}

void printArt(char art[ART_SIZE][CHAR_SIZE]) {
    int i, j;

    for (i = 0; i < ART_SIZE; i++) {
        for (j = 0; j < CHAR_SIZE; j++) {
            if (art[i][j] == '\n') {
                printf("%s", "|");
                continue;
            }

            printf("%c", art[i][j]);
        }
        printf("|\n");
    }
}