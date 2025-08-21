//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORDS_LENGTH 20

char *words[MAX_WORDS];
int num_words = 0;

void load_words(void) {
    FILE *file;
    char line[MAX_WORDS_LENGTH];
    char *word;

    file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open words file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORDS_LENGTH, file)!= NULL) {
        word = strtok(line, " ");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many words in file.\n");
                exit(1);
            }
            words[num_words++] = word;
            word = strtok(NULL, " ");
        }
    }

    fclose(file);
}

void generate_theory(void) {
    srand(time(NULL));
    int i, j;
    char theory[MAX_WORDS_LENGTH * 10];

    for (i = 0; i < 10; i++) {
        j = rand() % num_words;
        strcat(theory, words[j]);
        strcat(theory, " ");
    }

    printf("Random conspiracy theory: %s\n", theory);
}

int main(void) {
    load_words();
    generate_theory();

    return 0;
}