//Falcon2-11B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

int main() {
    // Generate random DNA sequence
    char dna[1000];
    for (int i = 0; i < 1000; i++) {
        dna[i] = 'A' + (rand() % 4);
    }
    
    // Print DNA sequence
    printf("DNA sequence:\n");
    for (int i = 0; i < strlen(dna); i++) {
        printf("%c", dna[i]);
    }
    printf("\n");
    
    // Simulate sequencing
    char sequencing[1000];
    for (int i = 0; i < 1000; i++) {
        sequencing[i] = 'N';
    }
    int current_position = 0;
    while (current_position < 1000) {
        int read_length = rand() % 50;
        for (int j = 0; j < read_length; j++) {
            int base_index = rand() % 4;
            if (dna[current_position + j] == 'A') {
                sequencing[current_position + j] = 'A';
            } else if (dna[current_position + j] == 'T') {
                sequencing[current_position + j] = 'T';
            } else if (dna[current_position + j] == 'C') {
                sequencing[current_position + j] = 'C';
            } else {
                sequencing[current_position + j] = 'G';
            }
        }
        current_position += read_length;
    }
    
    // Print simulated sequencing
    printf("Simulated sequencing:\n");
    for (int i = 0; i < strlen(sequencing); i++) {
        printf("%c", sequencing[i]);
    }
    printf("\n");
    
    return 0;
}