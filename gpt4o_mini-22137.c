//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQ_LENGTH 1000
#define NUM_SEQUENCES 10
#define ALPHABET "ACGT"

void generateRandomSequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = ALPHABET[rand() % 4];
    }
    sequence[length] = '\0';
}

void printFrequencies(char* sequence) {
    int freq[4] = {0}; // A, C, G, T
    for (int i = 0; sequence[i]; i++) {
        switch (sequence[i]) {
            case 'A':
                freq[0]++;
                break;
            case 'C':
                freq[1]++;
                break;
            case 'G':
                freq[2]++;
                break;
            case 'T':
                freq[3]++;
                break;
        }
    }

    printf("Nucleotide Frequencies:\n");
    printf("A: %d\n", freq[0]);
    printf("C: %d\n", freq[1]);
    printf("G: %d\n", freq[2]);
    printf("T: %d\n", freq[3]);
}

float calculateGCContent(char* sequence) {
    int gcCount = 0;
    int totalCount = 0;
    
    for (int i = 0; sequence[i]; i++) {
        if (sequence[i] == 'G' || sequence[i] == 'C') {
            gcCount++;
        }
        totalCount++;
    }

    return totalCount > 0 ? (float)gcCount / totalCount * 100 : 0.0;
}

void saveSequenceToFile(const char* filename, char* sequence) {
    FILE* file = fopen(filename, "w");
    if (file != NULL) {
        fprintf(file, "%s\n", sequence);
        fclose(file);
        printf("Sequence saved to %s\n", filename);
    } else {
        perror("Unable to open file");
    }
}

void simulateGenomeSequencing() {
    char sequence[MAX_SEQ_LENGTH + 1];
    srand(time(NULL));

    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int seqLength = rand() % (MAX_SEQ_LENGTH - 1) + 1; // Length between 1 and MAX_SEQ_LENGTH
        generateRandomSequence(sequence, seqLength);
        
        printf("Generated Sequence %d: %s\n", i + 1, sequence);
        printFrequencies(sequence);
        printf("GC Content: %.2f%%\n", calculateGCContent(sequence));

        char filename[20];
        snprintf(filename, sizeof(filename), "sequence_%d.txt", i + 1);
        saveSequenceToFile(filename, sequence);
        printf("\n");
    }
}

int main() {
    simulateGenomeSequencing();
    return 0;
}