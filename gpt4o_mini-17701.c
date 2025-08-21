//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 1000
#define MAX_SEQUENCE_NAME_LENGTH 50
#define NUM_NUCLEOTIDES 4

const char nucleotides[NUM_NUCLEOTIDES] = {'A', 'C', 'G', 'T'};

typedef struct {
    char name[MAX_SEQUENCE_NAME_LENGTH];
    char sequence[SEQUENCE_LENGTH + 1];  // +1 for null terminator
} GenomeSequence;

void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % NUM_NUCLEOTIDES];
    }
    sequence[length] = '\0';  // Null-terminate the string
}

void print_genome_sequence(const GenomeSequence *genome) {
    printf("Sequence Name: %s\n", genome->name);
    printf("Sequence: %s\n", genome->sequence);
}

void save_sequence_to_file(const GenomeSequence *genome, const char *filename) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        printf("Could not open file %s for writing.\n", filename);
        return;
    }
    fprintf(file, ">%s\n%s\n", genome->name, genome->sequence);
    fclose(file);
    printf("Saved sequence to %s\n", filename);
}

int main() {
    srand(time(NULL));  // Initialize random seed
    GenomeSequence genome;

    // Define a sequence name
    printf("Enter the sequence name (max %d characters): ", MAX_SEQUENCE_NAME_LENGTH - 1);
    fgets(genome.name, MAX_SEQUENCE_NAME_LENGTH, stdin);
    genome.name[strcspn(genome.name, "\n")] = 0;  // Remove the newline character

    // Generate a random genome sequence
    generate_random_sequence(genome.sequence, SEQUENCE_LENGTH);

    // Print the generated genome sequence
    print_genome_sequence(&genome);
    
    // Save to file
    save_sequence_to_file(&genome, "genome_sequences.txt");

    // Generate another sequence with a different name
    printf("Generating another sequence...\n");
    strcpy(genome.name, "Random_Genome_2");
    generate_random_sequence(genome.sequence, SEQUENCE_LENGTH);
    print_genome_sequence(&genome);
    save_sequence_to_file(&genome, "genome_sequences.txt");

    // Generate a third sequence with a different name
    printf("Generating a third sequence...\n");
    strcpy(genome.name, "Random_Genome_3");
    generate_random_sequence(genome.sequence, SEQUENCE_LENGTH);
    print_genome_sequence(&genome);
    save_sequence_to_file(&genome, "genome_sequences.txt");

    // Indicate successful program completion
    printf("All sequences generated and saved successfully.\n");

    return 0;
}