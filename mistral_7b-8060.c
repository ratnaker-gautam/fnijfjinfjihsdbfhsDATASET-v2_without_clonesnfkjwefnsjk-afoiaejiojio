//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GENome_Length 10000
#define ALPHABET_SIZE 4

char genome[GENome_Length];
char bases[ALPHABET_SIZE] = {'A', 'C', 'G', 'T'};

void generate_genome() {
    int base_index, i;
    for (i = 0; i < GENome_Length; i++) {
        base_index = rand() % ALPHABET_SIZE;
        genome[i] = bases[base_index];
    }
}

void print_genome() {
    int i;
    for (i = 0; i < GENome_Length; i++) {
        printf("%c", genome[i]);
    }
    printf("\n");
}

void sequence(char *reference, char *query, int query_length) {
    int i, j, match_count = 0;
    for (i = 0; i < (GENome_Length - query_length + 1); i++) {
        for (j = 0; j < query_length; j++) {
            if (reference[i + j] != query[j]) {
                break;
            }
        }
        if (j == query_length) {
            match_count++;
        }
    }
    printf("Match count: %d\n", match_count);
}

int main() {
    srand(time(NULL));
    generate_genome();
    printf("Randomly generated genome:\n");
    print_genome();
    char query[20] = "ACTAGACTAGACTAGA";
    sequence(genome, query, strlen(query));
    return 0;
}