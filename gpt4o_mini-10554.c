//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_GENES 10
#define SEQUENCE_PAD 3

// Gene structure
typedef struct {
    char name[20];
    char sequence[MAX_SEQUENCE_LENGTH];
} Gene;

// Function prototypes
void randomSequence(char* seq, int length);
void displayGeneData(Gene* genes, int count);
void simulateGenome(Gene* genes, int count);
void transformSequence(char* seq, int length);
void shiftLeft(char* seq, int length);
void shiftRight(char* seq, int length);
void reverseSequence(char* seq);

int main() {
    srand(time(NULL));
    Gene genes[MAX_GENES];
    int geneCount = 0;
    
    // Simulating random genes
    for (int i = 0; i < MAX_GENES; i++) {
        sprintf(genes[i].name, "Gene_%d", i + 1);
        randomSequence(genes[i].sequence, rand() % (MAX_SEQUENCE_LENGTH - SEQUENCE_PAD) + SEQUENCE_PAD);
        geneCount++;
    }
    
    printf("Original Gene Data:\n");
    displayGeneData(genes, geneCount);
    
    printf("\nSimulated Genome Transformations:\n");
    simulateGenome(genes, geneCount);
    
    return 0;
}

// Generate a random DNA sequence
void randomSequence(char* seq, int length) {
    const char nucleotides[] = "ACGT";
    for (int i = 0; i < length; i++) {
        seq[i] = nucleotides[rand() % 4];
    }
    seq[length] = '\0';
}

// Display gene data
void displayGeneData(Gene* genes, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s: %s\n", genes[i].name, genes[i].sequence);
    }
}

// Simulate various transformations on the genome
void simulateGenome(Gene* genes, int count) {
    for (int i = 0; i < count; i++) {
        printf("Transforming %s:\n", genes[i].name);
        
        // Shift left
        shiftLeft(genes[i].sequence, strlen(genes[i].sequence));
        printf(" Shifted Left: %s\n", genes[i].sequence);
        
        // Shift right
        shiftRight(genes[i].sequence, strlen(genes[i].sequence));
        printf(" Shifted Right: %s\n", genes[i].sequence);
        
        // Reverse sequence
        reverseSequence(genes[i].sequence);
        printf(" Reversed: %s\n", genes[i].sequence);
        
        // Transform back to original
        randomSequence(genes[i].sequence, strlen(genes[i].sequence));
        printf(" Restored: %s\n\n", genes[i].sequence);
    }
}

// Shift the sequence to the left
void shiftLeft(char* seq, int length) {
    if (length <= 1) return;

    char temp = seq[0];
    for (int i = 0; i < length - 1; i++) {
        seq[i] = seq[i + 1];
    }
    seq[length - 1] = temp;
}

// Shift the sequence to the right
void shiftRight(char* seq, int length) {
    if (length <= 1) return;

    char temp = seq[length - 1];
    for (int i = length - 1; i > 0; i--) {
        seq[i] = seq[i - 1];
    }
    seq[0] = temp;
}

// Reverse the sequence
void reverseSequence(char* seq) {
    int length = strlen(seq);
    for (int i = 0; i < length / 2; i++) {
        char temp = seq[i];
        seq[i] = seq[length - 1 - i];
        seq[length - 1 - i] = temp;
    }
}