//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the nucleotide bases
#define A 0
#define C 1
#define G 2
#define T 3

// Define the number of nucleotides in the genome
#define GENOME_SIZE 1000000

// Define the mutation rate
#define MUTATION_RATE 0.001

// Define the simulation time
#define SIMULATION_TIME 10000

// Define the structure of the genome
struct genome {
    char *sequence;
    int length;
};

// Function to initialize the genome with random nucleotides
void initialize_genome(struct genome *genome) {
    genome->sequence = NULL;
    genome->length = 0;

    genome->sequence = (char *) malloc(GENOME_SIZE * sizeof(char));
    if (genome->sequence == NULL) {
        printf("Error: Could not allocate memory for genome.\n");
        exit(1);
    }

    for (int i = 0; i < GENOME_SIZE; i++) {
        genome->sequence[i] = (char) ('A' + rand() % 4);
    }

    genome->length = GENOME_SIZE;
}

// Function to mutate the genome
void mutate_genome(struct genome *genome) {
    for (int i = 0; i < genome->length; i++) {
        if (rand() % 100 < MUTATION_RATE) {
            int base = rand() % 4;
            genome->sequence[i] = (char) ('A' + base);
        }
    }
}

// Function to print the genome
void print_genome(struct genome *genome) {
    for (int i = 0; i < genome->length; i++) {
        printf("%c", genome->sequence[i]);
    }
    printf("\n");
}

// Function to simulate the evolution of the genome over time
void simulate_evolution(struct genome *genome, int simulation_time) {
    srand(time(NULL));

    for (int i = 0; i < simulation_time; i++) {
        mutate_genome(genome);
    }
}

int main() {
    struct genome genome;
    initialize_genome(&genome);

    printf("Initial Genome:\n");
    print_genome(&genome);

    simulate_evolution(&genome, SIMULATION_TIME);

    printf("Final Genome:\n");
    print_genome(&genome);

    return 0;
}