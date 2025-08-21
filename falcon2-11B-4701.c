//Falcon2-11B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char sequence[100];
    int length;
} Genome;

void printGenome(Genome *g) {
    int i;
    for (i = 0; i < g->length; i++) {
        printf("%c", g->sequence[i]);
    }
    printf("\n");
}

double calculateGCContent(Genome *g) {
    int i;
    double GCContent = 0;
    int countC = 0, countG = 0;
    for (i = 0; i < g->length; i++) {
        if (g->sequence[i] == 'C' || g->sequence[i] == 'G') {
            countC++;
            countG++;
        }
    }
    GCContent = ((double)countC + countG) / g->length;
    return GCContent;
}

int main() {
    int i, j;
    char sequence[100];
    Genome *genome;
    double GCContent;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 100; j++) {
            sequence[j] = 'A' + (rand() % 3);
        }
        genome = malloc(sizeof(Genome));
        strcpy(genome->sequence, sequence);
        genome->length = strlen(sequence);
        GCContent = calculateGCContent(genome);
        printf("Sequence: %s\n", genome->sequence);
        printf("GC Content: %.2f\n", GCContent);
        free(genome);
    }
    return 0;
}