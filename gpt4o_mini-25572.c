//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_GENOME_LENGTH 10000
#define SEQUENCE_LENGTH 50

// Function to generate a random nucleotide
char random_nucleotide() {
    int rand_num = rand() % 4;
    switch (rand_num) {
        case 0: return 'A'; // Adenine
        case 1: return 'T'; // Thymine
        case 2: return 'C'; // Cytosine
        case 3: return 'G'; // Guanine
        default: return 'A'; // Fallback
    }
}

// Function to generate a random genome sequence
void generate_genome(char *genome, size_t length) {
    for (size_t i = 0; i < length; i++) {
        genome[i] = random_nucleotide();
    }
    genome[length] = '\0'; // Null-terminate the string
}

// Function to simulate sequencing a small region of the genome
char* simulate_sequence_region(const char* genome, size_t start, size_t length) {
    if (start + length > MAX_GENOME_LENGTH) {
        fprintf(stderr, "Error: Attempting to sequence beyond genome length!\n");
        exit(EXIT_FAILURE);
    }
    
    char *sequence = (char*)malloc((length + 1) * sizeof(char));
    strncpy(sequence, genome + start, length);
    sequence[length] = '\0'; // Null-terminate the string
    
    return sequence;
}

// Function to calculate GC content
double calculate_gc_content(const char* sequence) {
    int gc_count = 0;
    int total_count = strlen(sequence);
    
    for (int i = 0; i < total_count; i++) {
        if (sequence[i] == 'G' || sequence[i] == 'C') {
            gc_count++;
        }
    }
    
    return (double)gc_count / total_count * 100; // Return GC content as a percentage
}

// Function to simulate the genome sequencing process
void genome_sequencing_simulator() {
    srand(time(NULL)); // Seed the random number generator
    char genome[MAX_GENOME_LENGTH + 1]; // Genome array
    generate_genome(genome, MAX_GENOME_LENGTH); // Generate the genome

    printf("🚀 Welcome to the C Genome Sequencing Simulator! 🚀\n");
    printf("🌿 A randomly generated genome has been created. 🌿\n");
    
    size_t start_position = rand() % (MAX_GENOME_LENGTH - SEQUENCE_LENGTH + 1);
    printf("📍 Starting position for sequencing: %zu\n", start_position);
    
    char *sequenced_region = simulate_sequence_region(genome, start_position, SEQUENCE_LENGTH);
    printf("🧬 Sequenced Region: %s\n", sequenced_region);
    
    double gc_content = calculate_gc_content(sequenced_region);
    printf("📊 GC Content of this region: %.2f%%\n", gc_content);
    
    free(sequenced_region); // Clean up the allocated memory
    printf("✨ Simulation complete! Thank you for using the simulator. ✨\n");
}

int main() {
    genome_sequencing_simulator(); // Run the simulator
    return 0; // Exit the program successfully
}