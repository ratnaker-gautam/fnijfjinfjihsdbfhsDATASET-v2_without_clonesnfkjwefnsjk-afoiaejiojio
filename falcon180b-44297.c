//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_GENOME_LENGTH 1000000
#define MAX_GENOME_SEQUENCES 100

struct GenomeSequence {
    char name[MAX_LINE_LENGTH];
    char sequence[MAX_GENOME_LENGTH];
};

int loadGenomeSequences(struct GenomeSequence *sequences, int maxSequences, FILE *file) {
    int numSequences = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *name = strtok(line, "\t");
        char *sequence = strtok(NULL, "\n");

        if (name == NULL || sequence == NULL) {
            fprintf(stderr, "Invalid line format: %s\n", line);
            continue;
        }

        if (numSequences >= maxSequences) {
            fprintf(stderr, "Maximum number of sequences reached: %d\n", maxSequences);
            break;
        }

        strncpy(sequences[numSequences].name, name, MAX_LINE_LENGTH - 1);
        strncpy(sequences[numSequences].sequence, sequence, MAX_GENOME_LENGTH - 1);

        numSequences++;
    }

    return numSequences;
}

int main() {
    FILE *inputFile = fopen("genome.txt", "r");

    if (inputFile == NULL) {
        fprintf(stderr, "Error opening input file: genome.txt\n");
        return 1;
    }

    int numSequences;
    struct GenomeSequence genomeSequences[MAX_GENOME_SEQUENCES];

    numSequences = loadGenomeSequences(genomeSequences, MAX_GENOME_SEQUENCES, inputFile);

    fclose(inputFile);

    for (int i = 0; i < numSequences; i++) {
        printf("Name: %s\nSequence: %s\n\n", genomeSequences[i].name, genomeSequences[i].sequence);
    }

    return 0;
}