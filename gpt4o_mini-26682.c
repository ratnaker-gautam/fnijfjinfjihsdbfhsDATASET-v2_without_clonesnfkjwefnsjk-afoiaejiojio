//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 100
#define ALPHABET "ACGT"

typedef struct {
    char sequence[MAX_GENOME_LENGTH];
    int length;
} Genome;

void generate_genome(Genome *g) {
    g->length = rand() % (MAX_GENOME_LENGTH - 1) + 1; // Length between 1 and MAX_GENOME_LENGTH
    for (int i = 0; i < g->length; i++) {
        g->sequence[i] = ALPHABET[rand() % 4];
    }
    g->sequence[g->length] = '\0'; // Null-terminate the string
}

void print_genome(const Genome *g) {
    printf("In fair Verona, where we lay our scene,\n");
    printf("A noble genome, with bases coded seen:\n");
    printf("Sequence: %s (Length: %d)\n", g->sequence, g->length);
    printf("But what is this? A mutation! A fate unforeseen.\n");    
}

void mutate_genome(Genome *g, float mutation_rate) {
    for (int i = 0; i < g->length; i++) {
        if ((rand() % 100) < (mutation_rate * 100)) {
            char old_base = g->sequence[i];
            do {
                g->sequence[i] = ALPHABET[rand() % 4];
            } while (g->sequence[i] == old_base); // Ensure base changes
            printf("Alas! The base at position %d changed from %c to %c.\n", i + 1, old_base, g->sequence[i]);
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    
    Genome romeo, juliet;
    
    generate_genome(&romeo);
    print_genome(&romeo);

    generate_genome(&juliet);
    print_genome(&juliet);

    float mutation_rate = 0.1; // 10% mutation chance
    printf("Oh, cruel fate! Let us introduce mutation...\n");
    
    mutate_genome(&romeo, mutation_rate);
    print_genome(&romeo);

    mutate_genome(&juliet, mutation_rate);
    print_genome(&juliet);

    printf("Thus takes our tale of genomes and their plight,\n");
    printf("In this noble game of genes, let all take flight.\n");
    
    return 0;
}