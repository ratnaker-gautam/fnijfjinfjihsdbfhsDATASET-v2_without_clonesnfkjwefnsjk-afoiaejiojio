//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_ALLELES 4
#define MAX_MUTATIONS 10

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int length;
    int num_alleles;
    int mutations[MAX_MUTATIONS];
} Genome;

void generate_genome(Genome* genome) {
    srand(time(NULL));
    for (int i = 0; i < MAX_SEQUENCE_LENGTH; i++) {
        genome->sequence[i] = rand() % 4 + 1; // A, C, G, or T
    }
    genome->length = strlen(genome->sequence);
    genome->num_alleles = 0;
}

void mutate_genome(Genome* genome) {
    int rand_pos = rand() % genome->length;
    int rand_allele = rand() % MAX_ALLELES;
    int new_allele = rand() % MAX_ALLELES;

    if (genome->sequence[rand_pos] == new_allele) {
        return; // No mutation
    }

    genome->sequence[rand_pos] = new_allele;
    genome->mutations[genome->num_alleles++] = rand_pos;
}

void print_genome(Genome* genome) {
    printf("Sequence: %s\n", genome->sequence);
    printf("Length: %d\n", genome->length);
    printf("Num alleles: %d\n", genome->num_alleles);
    printf("Mutations:\n");
    for (int i = 0; i < genome->num_alleles; i++) {
        printf("%d\n", genome->mutations[i]);
    }
}

int main() {
    Genome genome;
    generate_genome(&genome);

    int num_mutations = 0;
    while (num_mutations < MAX_MUTATIONS) {
        mutate_genome(&genome);
        num_mutations++;
    }

    print_genome(&genome);

    return 0;
}