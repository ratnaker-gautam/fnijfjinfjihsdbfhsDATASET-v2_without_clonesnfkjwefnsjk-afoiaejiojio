//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TERMS 10
#define MAX_WORDS 50

typedef struct {
    char term[MAX_WORDS];
    int probability;
} ConspiracyTerm;

ConspiracyTerm terms[MAX_TERMS];
int num_terms = 0;

void read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    char line[MAX_WORDS];
    char *token;

    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        token = strtok(line, " ");
        if (token != NULL) {
            strcpy(terms[num_terms].term, token);
            terms[num_terms].probability = rand() % 100 + 1;
            num_terms++;
        }

        while ((token = strtok(NULL, " ")) != NULL) {
            strcpy(terms[num_terms].term, token);
            terms[num_terms].probability = rand() % 100 + 1;
            num_terms++;
        }
    }

    fclose(file);
}

void generate_conspiracy_theory(int num_words) {
    int i, j, k;
    int total_probability = 0;

    for (i = 0; i < num_terms; i++) {
        total_probability += terms[i].probability;
    }

    for (i = 0; i < num_words; i++) {
        int random_index = rand() % total_probability;
        int accumulated_probability = 0;

        for (j = 0; j < num_terms; j++) {
            accumulated_probability += terms[j].probability;

            if (random_index < accumulated_probability) {
                printf("%s ", terms[j].term);
                break;
            }
        }
    }

    printf("\n");
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    read_file(argv[1]);
    int num_words = rand() % (MAX_WORDS / 2) + (MAX_WORDS / 2);
    generate_conspiracy_theory(num_words);

    return EXIT_SUCCESS;
}