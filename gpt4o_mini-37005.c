//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define NUM_BASES 4
#define MAX_INSERTIONS 10
#define MAX_DELETIONS 10

const char bases[NUM_BASES] = {'A', 'T', 'C', 'G'};

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int length;
} Genome;

void initialize_genome(Genome *genome) {
    genome->length = 0;
    memset(genome->sequence, 0, sizeof(genome->sequence));
}

void generate_random_genome(Genome *genome, int length) {
    for (int i = 0; i < length; i++) {
        genome->sequence[i] = bases[rand() % NUM_BASES];
    }
    genome->length = length;
    genome->sequence[genome->length] = '\0'; // Null-terminate the string
}

void print_genome(const Genome *genome) {
    printf("Here lies a romantic DNA sequence:\n");
    printf("%s\n", genome->sequence);
}

void simulate_insertions(Genome *genome) {
    int num_insertions = rand() % MAX_INSERTIONS + 1;
    for (int i = 0; i < num_insertions; i++) {
        int position = rand() % (genome->length + 1);
        char insertion = bases[rand() % NUM_BASES];
        
        // Shift the existing sequence to make room for the insertion
        for (int j = genome->length; j > position; j--) {
            genome->sequence[j + 1] = genome->sequence[j];
        }
        genome->sequence[position] = insertion;
        genome->length++;
        genome->sequence[genome->length] = '\0'; // Null-terminate the string
    }
}

void simulate_deletions(Genome *genome) {
    int num_deletions = rand() % MAX_DELETIONS + 1;
    for (int i = 0; i < num_deletions; i++) {
        if (genome->length == 0) return; // Nothing left to delete
        int position = rand() % genome->length;

        // Shift the remaining sequence left
        for (int j = position; j < genome->length - 1; j++) {
            genome->sequence[j] = genome->sequence[j + 1];
        }
        genome->length--;
        genome->sequence[genome->length] = '\0'; // Null-terminate the string
    }
}

void romantic_simulation() {
    srand(time(0));
    
    Genome myGenome;
    initialize_genome(&myGenome);

    // Generate a random base genome of length 100
    generate_random_genome(&myGenome, 100);
    print_genome(&myGenome);

    // Simulate life’s twists and turns
    printf("\nAh, life can be unpredictable! Let's add some twists...\n");
    simulate_insertions(&myGenome);
    print_genome(&myGenome);

    // Even more unpredictability!
    printf("\nAnd let us not forget the moments we must let go...\n");
    simulate_deletions(&myGenome);
    print_genome(&myGenome);

    // Final declaration of love
    printf("\nIn the end, should we not embrace our final sequence, so complex and beautiful...\n");
    printf("Here lies the essence of genetic romance:\n");
    printf("Love, like our sequence, is ever changing, yet remains uniquely ours:\n");
    print_genome(&myGenome);
}

int main() {
    romantic_simulation();
    return 0;
}