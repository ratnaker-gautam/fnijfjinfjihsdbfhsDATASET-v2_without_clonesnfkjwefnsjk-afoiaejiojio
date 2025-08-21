//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQ_LENGTH 100
#define NUM_SEQUENCES 5

const char *nucleotides = "ACGT";

void generate_random_sequence(char *seq, int length) {
    for (int i = 0; i < length; i++) {
        seq[i] = nucleotides[rand() % 4];
    }
    seq[length] = '\0'; // Null-terminate the sequence
}

void mutate_sequence(char *seq, int mutation_rate) {
    for (int i = 0; i < SEQ_LENGTH; i++) {
        if (rand() % 100 < mutation_rate) { // Determine if mutation occurs
            char original = seq[i];
            char new_nuc;
            do {
                new_nuc = nucleotides[rand() % 4];
            } while (new_nuc == original); // Ensure new nucleotide is different

            seq[i] = new_nuc; // Apply mutation
        }
    }
}

void print_sequence(const char *seq) {
    printf("%s\n", seq);
}

void save_sequence_to_file(const char *seq, const char *file_name) {
    FILE *file = fopen(file_name, "a");
    if (file) {
        fprintf(file, "%s\n", seq);
        fclose(file);
    } else {
        perror("Unable to open file for saving sequence");
    }
}

void simulate_genome_sequencing(int sequences, int mutation_rate) {
    char sequence[SEQ_LENGTH + 1];
    char mutated_sequence[SEQ_LENGTH + 1];
    char file_name[] = "sequences.txt";

    // Generate and print sequences
    for (int i = 0; i < sequences; i++) {
        generate_random_sequence(sequence, SEQ_LENGTH);
        printf("Original Sequence %d: ", i + 1);
        print_sequence(sequence);
        
        // Mutate sequence and print
        strcpy(mutated_sequence, sequence);
        mutate_sequence(mutated_sequence, mutation_rate);
        printf("Mutated Sequence %d: ", i + 1);
        print_sequence(mutated_sequence);
        
        // Save the mutated sequence to a file
        save_sequence_to_file(mutated_sequence, file_name);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    int mutation_rate = 5; // Mutation rate in percent

    printf("Genome Sequencing Simulator\n");
    printf("Generating %d sequences with mutation rate of %d%%...\n", NUM_SEQUENCES, mutation_rate);
    
    simulate_genome_sequencing(NUM_SEQUENCES, mutation_rate);
    
    printf("Sequencing completed. The mutated sequences have been saved to 'sequences.txt'.\n");
    return 0;
}