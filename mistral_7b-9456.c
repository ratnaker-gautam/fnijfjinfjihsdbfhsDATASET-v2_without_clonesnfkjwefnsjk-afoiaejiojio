//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define SIZE 1000
#define WORD_SIZE 50

void generate_word(char *word) {
    int i, j;
    char vowels[] = "aeiouAEIOU";
    char consonants[] = "bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ";

    word[0] = vowels[rand() % 11];

    for (i = 1; i < WORD_SIZE; i++) {
        if (i % 2 == 0) {
            word[i] = vowels[rand() % 11];
        } else {
            word[i] = consonants[rand() % 26];
        }
    }

    word[WORD_SIZE] = '\0';
}

void print_surreal_sentence(void) {
    char words[SIZE][WORD_SIZE];
    int i, j, k;

    for (i = 0; i < SIZE; i++) {
        generate_word(words[i]);
        printf("%s", words[i]);

        if (i != SIZE - 1) {
            j = rand() % 5;
            k = rand() % 10;

            printf(" %s%s",
                words[i + j] + (rand() % WORD_SIZE),
                words[i + k] + (rand() % WORD_SIZE));

            i += j + k;
        }

        printf(" %s\n", words[0]);
    }
}

int main(void) {
    srand(time(NULL));

    print_surreal_sentence();

    return EXIT_SUCCESS;
}