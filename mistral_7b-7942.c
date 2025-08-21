//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GENome_SIZE 100000
#define ALPHABET_SIZE 4
#define READ_LEN 50

typedef struct {
    int pos;
    char nucleotide;
} Event;

void generate_random_genome(char genome[]) {
    srand(time(NULL));
    for (int i = 0; i < GENome_SIZE; i++) {
        genome[i] = random() % ALPHABET_SIZE + 'A';
    }
}

void read_sequence(char genome[], int start, int end, char read[]) {
    for (int i = start; i < end; i++) {
        read[i - start] = genome[i];
    }
    read[end - start] = '\0';
}

void simulate_reading(char genome[], int num_reads, char reads[][READ_LEN]) {
    for (int i = 0; i < num_reads; i++) {
        int start, end;
        start = rand() % (GENome_SIZE - READ_LEN + 1);
        end = start + READ_LEN;
        read_sequence(genome, start, end, reads[i]);
    }
}

void print_reads(char reads[][READ_LEN], int num_reads) {
    for (int i = 0; i < num_reads; i++) {
        printf("Read %d: %s\n", i + 1, reads[i]);
    }
}

int main() {
    char genome[GENome_SIZE];
    char reads[10][READ_LEN];

    generate_random_genome(genome);

    printf("Random Genome:\n");
    printf("%s\n", genome);

    int num_reads = 10;
    simulate_reading(genome, num_reads, reads);

    printf("\nSequenced Reads:\n");
    print_reads(reads, num_reads);

    return 0;
}