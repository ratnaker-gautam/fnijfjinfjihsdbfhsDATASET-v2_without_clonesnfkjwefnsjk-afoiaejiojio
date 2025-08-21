//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_LENGTH 20

char *words[MAX_WORDS];
int num_words;

void load_words(void) {
    FILE *file;
    char line[MAX_LENGTH];
    int i;

    file = fopen("words.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file.\n");
        exit(1);
    }

    num_words = 0;
    while (fgets(line, MAX_LENGTH, file)!= NULL) {
        words[num_words] = strdup(line);
        num_words++;
    }

    fclose(file);
}

void generate_theory(void) {
    srand(time(NULL));

    int num_conspiracies = rand() % 10 + 1;
    printf("Theory: ");

    for (int i = 0; i < num_conspiracies; i++) {
        int word_index = rand() % num_words;
        printf("%s ", words[word_index]);

        if (i < num_conspiracies - 1) {
            printf("and ");
        }
    }

    printf(".\n");
}

int main(void) {
    load_words();

    while (1) {
        generate_theory();
    }

    return 0;
}