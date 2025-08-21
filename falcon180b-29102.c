//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_LENGTH 20

char *words[MAX_WORDS];
int word_count;

void load_words(void) {
    FILE *file;
    char line[MAX_LENGTH];
    char *word;

    file = fopen("words.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open words file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LENGTH, file)!= NULL) {
        word = strtok(line, "\n");
        if (word!= NULL) {
            words[word_count++] = word;
        }
    }

    fclose(file);
}

void generate_theory(void) {
    int i, j, k;
    char theory[MAX_LENGTH];

    srand(time(NULL));

    for (i = 0; i < word_count; i++) {
        j = rand() % word_count;
        k = rand() % MAX_LENGTH;

        strncat(theory, words[j], k);
        strcat(theory, " ");
    }

    printf("Theory: %s\n", theory);
}

int main(void) {
    load_words();
    generate_theory();

    return 0;
}