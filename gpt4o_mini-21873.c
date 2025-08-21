//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MOTIF "ATG"

void generate_random_sequence(char *sequence, int length) {
    const char nucleotides[] = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

double calculate_gc_content(const char *sequence, int length) {
    int gc_count = 0;
    for (int i = 0; i < length; i++) {
        if (sequence[i] == 'G' || sequence[i] == 'C') {
            gc_count++;
        }
    }
    return ((double)gc_count / length) * 100; // Return GC content as a percentage
}

void generate_complementary_sequence(const char *sequence, char *complementary, int length) {
    for (int i = 0; i < length; i++) {
        switch (sequence[i]) {
            case 'A':
                complementary[i] = 'T';
                break;
            case 'T':
                complementary[i] = 'A';
                break;
            case 'C':
                complementary[i] = 'G';
                break;
            case 'G':
                complementary[i] = 'C';
                break;
        }
    }
    complementary[length] = '\0'; // Null-terminate the string
}

int search_motif(const char *sequence, const char *motif) {
    int count = 0;
    const char *ptr = sequence;
    while ((ptr = strstr(ptr, motif)) != NULL) {
        count++;
        ptr++; // Move past the last found motif
    }
    return count;
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char sequence[MAX_SEQUENCE_LENGTH + 1];
    char complementary_sequence[MAX_SEQUENCE_LENGTH + 1];

    // Generate a random DNA sequence
    int sequence_length = rand() % (MAX_SEQUENCE_LENGTH - 1) + 1; // Random length from 1 to MAX_SEQUENCE_LENGTH
    generate_random_sequence(sequence, sequence_length);
    printf("Generated DNA Sequence: %s\n", sequence);

    // Calculate GC content
    double gc_content = calculate_gc_content(sequence, sequence_length);
    printf("GC Content: %.2f%%\n", gc_content);

    // Generate complementary sequence
    generate_complementary_sequence(sequence, complementary_sequence, sequence_length);
    printf("Complementary Sequence: %s\n", complementary_sequence);

    // Search for the motif
    int motif_count = search_motif(sequence, MOTIF);
    printf("Number of occurrences of motif '%s': %d\n", MOTIF, motif_count);

    return 0;
}