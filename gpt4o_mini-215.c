//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define BASE_COUNT 4

const char BASES[BASE_COUNT] = {'A', 'C', 'G', 'T'};

// Function to generate a random DNA sequence
void generateRandomGenome(char *genome, int length) {
    for (int i = 0; i < length; i++) {
        genome[i] = BASES[rand() % BASE_COUNT];
    }
    genome[length] = '\0';  // Null-terminate the string
}

// Function to simulate mutations in the DNA sequence
void simulateMutations(char *genome, float mutationRate) {
    int length = strlen(genome);
    for (int i = 0; i < length; i++) {
        if (((float)rand() / RAND_MAX) < mutationRate) {
            genome[i] = BASES[rand() % BASE_COUNT];  // Randomly mutate the base
        }
    }
}

// Function to save the genome to a file
void saveGenomeToFile(const char *filename, const char *genome) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "%s\n", genome);
    fclose(file);
}

// Function to read the genome from a file
void readGenomeFromFile(const char *filename, char *genome, int maxLength) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }
    fgets(genome, maxLength, file);
    fclose(file);
}

// Function to print the genome
void printGenome(const char *genome) {
    printf("Genome: %s\n", genome);
}

// Function to calculate the GC content of the genome
float calculateGCContent(const char *genome) {
    int gcCount = 0;
    int length = strlen(genome);
    for (int i = 0; i < length; i++) {
        if (genome[i] == 'G' || genome[i] == 'C') {
            gcCount++;
        }
    }
    return (float)gcCount / length * 100;  // Return as percentage
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    char genome[MAX_GENOME_LENGTH + 1];
    
    // Step 1: Generate a random genome
    int genomeLength = MAX_GENOME_LENGTH;
    generateRandomGenome(genome, genomeLength);
    printGenome(genome);
    
    // Step 2: Simulate mutations in the genome
    float mutationRate = 0.05;  // 5% mutation rate
    simulateMutations(genome, mutationRate);
    printGenome(genome);
    
    // Step 3: Calculate GC content
    float gcContent = calculateGCContent(genome);
    printf("GC Content: %.2f%%\n", gcContent);
    
    // Step 4: Save the genome to a file
    const char *filename = "genome.txt";
    saveGenomeToFile(filename, genome);
    printf("Genome saved to %s\n", filename);
    
    // Step 5: Read the genome back from the file and print it
    char readGenome[MAX_GENOME_LENGTH + 1];
    readGenomeFromFile(filename, readGenome, MAX_GENOME_LENGTH);
    printGenome(readGenome);
    
    return 0;
}