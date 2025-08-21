//LLAMA2-13B DATASET v1.0 Category: Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 3

void generate_poetry(void);

int main() {
    srand(time(NULL));

    generate_poetry();

    return 0;
}

void generate_poetry(void) {
    char words[10][MAX_WORD_LENGTH];
    int i, j, k;

    for (i = 0; i < 10; i++) {
        words[i][0] = ' ';
    }

    for (i = 0; i < 10; i++) {
        for (j = 0; j < MAX_WORD_LENGTH; j++) {
            words[i][j] = rand() % 97 + 32; // 'a' - 'z'
        }
    }

    for (i = 0; i < 10; i++) {
        for (j = 0; j < MAX_WORD_LENGTH; j++) {
            printf("%c", words[i][j]);
        }
        printf("\n");
    }

    for (i = 0; i < 10; i++) {
        for (j = 0; j < MAX_WORD_LENGTH; j++) {
            words[i][j] = tolower(words[i][j]);
        }
    }

    for (i = 0; i < 10; i++) {
        for (j = 0; j < MAX_WORD_LENGTH; j++) {
            if (words[i][j] == ' ' || words[i][j] == '\n') {
                words[i][j] = '>';
            }
        }
    }

    for (i = 0; i < 10; i++) {
        for (j = 0; j < MAX_WORD_LENGTH; j++) {
            printf("%c", words[i][j]);
        }
        printf("\n");
    }
}