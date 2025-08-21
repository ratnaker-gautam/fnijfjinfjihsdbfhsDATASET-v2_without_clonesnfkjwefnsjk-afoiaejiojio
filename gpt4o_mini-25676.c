//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define MAX_READ_LENGTH 100
#define NUM_READS 100
#define SEQUENCE_COUNT 4

const char *ALPHABETS[SEQUENCE_COUNT] = {"A", "C", "G", "T"};

void generate_genome(char *genome, int length) {
    for (int i = 0; i < length; i++) {
        int rand_index = rand() % SEQUENCE_COUNT;
        strcat(genome, ALPHABETS[rand_index]);
    }
}

void generate_reads(char **reads, int read_length, int count) {
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < read_length; j++) {
            int rand_index = rand() % SEQUENCE_COUNT;
            strcat(reads[i], ALPHABETS[rand_index]);
        }
    }
}

void simulate_sequencing(char *genome, char **reads, int read_count, int read_length) {
    for (int i = 0; i < read_count; i++) {
        int start_pos = rand() % (strlen(genome) - read_length);
        printf("Read %d: ", i + 1);
        for (int j = start_pos; j < start_pos + read_length; j++) {
            printf("%c", genome[j]);
        }
        printf("\n");
    }
}

void simulate_error_in_read(char *read, float error_rate) {
    for (int i = 0; i < strlen(read); i++) {
        float rand_val = (float)rand() / RAND_MAX; // generate a random float between 0.0 and 1.0
        if (rand_val < error_rate) {
            int rand_index = rand() % SEQUENCE_COUNT;
            read[i] = *ALPHABETS[rand_index]; // introduce an error by replacing the base
        }
    }
}

void print_genome(char *genome, int length) {
    printf("Genome: ");
    for (int i = 0; i < length; i++) {
        printf("%c", genome[i]);
    }
    printf("\n");
}

int main(void) {
    srand(time(NULL));
    
    char genome[MAX_GENOME_LENGTH + 1] = "";
    generate_genome(genome, MAX_GENOME_LENGTH);
    print_genome(genome, MAX_GENOME_LENGTH);

    char *reads[NUM_READS];
    for (int i = 0; i < NUM_READS; i++) {
        reads[i] = (char *)malloc((MAX_READ_LENGTH + 1) * sizeof(char));
        reads[i][0] = '\0'; // Initialize read string
    }
    
    generate_reads(reads, MAX_READ_LENGTH, NUM_READS);
    
    printf("\nGenerated Reads:\n");
    for (int i = 0; i < NUM_READS; i++) {
        printf("Read %d: %s\n", i + 1, reads[i]);
    }

    printf("\nSimulated Sequencing:\n");
    simulate_sequencing(genome, reads, NUM_READS, MAX_READ_LENGTH);

    printf("\nSimulating Sequencing Errors:\n");
    for (int i = 0; i < NUM_READS; i++) {
        simulate_error_in_read(reads[i], 0.05); // 5% error rate
        printf("Read %d with errors: %s\n", i + 1, reads[i]);
    }
    
    // Free allocated memory
    for (int i = 0; i < NUM_READS; i++) {
        free(reads[i]);
    }
    
    return 0;
}