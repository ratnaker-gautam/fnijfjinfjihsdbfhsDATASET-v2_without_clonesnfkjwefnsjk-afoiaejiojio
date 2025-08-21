//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 100
#define NUCLEOTIDES "ACGT"
#define SEQUENCING_TIME 3    // seconds for comedic effect

// Function to generate a random nucleotide
char random_nucleotide() {
    return NUCLEOTIDES[rand() % 4];
}

// Function to simulate sequencing
void simulate_sequencing(char *genome, int length) {
    printf("Initiating Genome Sequencing... 🧬\n\n");
    printf("Hold on tight! Sequencing will take a few moments...\n");
    
    for (int i = 0; i < length; i++) {
        printf("Sequencing nucleotide %d: %c... ", i + 1, genome[i]);
        fflush(stdout);
        sleep(SEQUENCING_TIME); // Wait to simulate time taken
        
        // Random bad sequencing jokes
        if (i % 5 == 0) {
            printf("Just kidding, I'm not lost in translation! 😂\n");
        } else {
            printf("Nailed it! 🔍\n");
        }
    }

    printf("\nSequencing complete! 🎉\n");
}

// Function to display the genome
void display_genome(char *genome, int length) {
    printf("The generated genome is: ");
    for (int i = 0; i < length; i++) {
        printf("%c", genome[i]);
    }
    printf("\n");
}

// Main function
int main() {
    srand(time(NULL));
    
    int genome_length = rand() % MAX_GENOME_LENGTH + 1; // Length between 1 and MAX_GENOME_LENGTH
    char *genome = malloc(genome_length + 1); // +1 for null terminator
    if (!genome) {
        fprintf(stderr, "Memory allocation failed! 😱\n");
        return 1;
    }

    // Fill the genome with random nucleotides
    for (int i = 0; i < genome_length; i++) {
        genome[i] = random_nucleotide();
    }
    genome[genome_length] = '\0'; // Null terminate the string

    // Display the generated genome
    display_genome(genome, genome_length);

    // Start the sequencing simulation
    simulate_sequencing(genome, genome_length);

    // Clean up
    free(genome);
    printf("\nAll done! Remember, DNA is not a hair-raising drama! 🧬💇\n");
    
    return 0;
}