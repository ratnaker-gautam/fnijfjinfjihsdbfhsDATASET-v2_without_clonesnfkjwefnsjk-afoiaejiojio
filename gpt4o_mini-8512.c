//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 10

void generate_random_dna(char *seq, int length) {
    const char *nucleotides = "ACGT";
    for (int i = 0; i < length; i++) {
        seq[i] = nucleotides[rand() % 4];
    }
    seq[length] = '\0'; // Null-terminate the string
}

double calculate_gc_content(const char *seq) {
    int gc_count = 0;
    int length = strlen(seq);
    
    for (int i = 0; i < length; i++) {
        if (seq[i] == 'G' || seq[i] == 'C') {
            gc_count++;
        }
    }
    
    return (double)gc_count / length * 100; // Return GC content as a percentage
}

void save_sequences_to_file(char sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH]) {
    FILE *file = fopen("sequences.txt", "w");
    if (file == NULL) {
        perror("Unable to open file for writing");
        return;
    }
    
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        fprintf(file, "Sequence %d: %s\n", i + 1, sequences[i]);
    }
    
    fclose(file);
    printf("Sequences saved to sequences.txt\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    char sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH];

    printf("Welcome to the C Genome Sequencing Simulator!\n");
    printf("Exploring the beauty of genetic sequences...\n");

    // Generate random DNA sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_random_dna(sequences[i], MAX_SEQUENCE_LENGTH - 1);
        printf("Generated Sequence %d: %s\n", i + 1, sequences[i]);
    }

    // Calculate and display GC content
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        double gc_content = calculate_gc_content(sequences[i]);
        printf("GC Content of Sequence %d: %.2f%%\n", i + 1, gc_content);
    }

    // Option to save sequences to a file
    char choice;
    printf("Do you want to save these sequences to a file? (y/n): ");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        save_sequences_to_file(sequences);
    } else {
        printf("Sequences will not be saved. Leaving the genetic exploration...\n");
    }

    printf("Thank you for using the C Genome Sequencing Simulator!\n");
    return 0;
}