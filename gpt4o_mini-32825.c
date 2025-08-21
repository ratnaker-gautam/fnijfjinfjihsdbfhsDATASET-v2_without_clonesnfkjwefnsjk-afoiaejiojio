//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GENOME_LENGTH 1000
#define SEGMENT_LENGTH 50

void generateGenome(char *genome, int length) {
    const char nucleotides[] = "ACGT";
    for (int i = 0; i < length; i++) {
        genome[i] = nucleotides[rand() % 4];
    }
    genome[length] = '\0'; // Null-terminate the string
}

void displaySegment(char *genome, int start, int length) {
    for (int i = start; i < start + length && i < GENOME_LENGTH; i++) {
        putchar(genome[i]);
    }
    putchar('\n');
}

void analyzeSegment(char *genome, int start, int length) {
    int counts[4] = {0}; // A, C, G, T
    for (int i = start; i < start + length && i < GENOME_LENGTH; i++) {
        switch (genome[i]) {
            case 'A': counts[0]++; break;
            case 'C': counts[1]++; break;
            case 'G': counts[2]++; break;
            case 'T': counts[3]++; break;
        }
    }
    printf("\nAnalysis of segment:\n");
    printf("A: %d\n", counts[0]);
    printf("C: %d\n", counts[1]);
    printf("G: %d\n", counts[2]);
    printf("T: %d\n", counts[3]);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char genome[GENOME_LENGTH + 1];
    generateGenome(genome, GENOME_LENGTH);

    printf("Generated Genome Sequence:\n");
    displaySegment(genome, 0, SEGMENT_LENGTH);

    int start;
    printf("Enter a starting position (0 to %d) to analyze a segment of length %d: ", GENOME_LENGTH - SEGMENT_LENGTH, SEGMENT_LENGTH);
    if (scanf("%d", &start) != 1 || start < 0 || start > GENOME_LENGTH - SEGMENT_LENGTH) {
        printf("Invalid starting position!\n");
        return 1;
    }

    printf("Segment from position %d:\n", start);
    displaySegment(genome, start, SEGMENT_LENGTH);
    
    analyzeSegment(genome, start, SEGMENT_LENGTH);

    return 0;
}