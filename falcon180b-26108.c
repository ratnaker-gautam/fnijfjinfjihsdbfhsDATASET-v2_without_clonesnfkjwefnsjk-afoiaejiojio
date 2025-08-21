//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQ_LEN 1000000
#define MAX_READ_LEN 100
#define NUM_READS 1000
#define NUM_MISMATCHES 3

char genome[MAX_SEQ_LEN];
char reads[NUM_READS][MAX_READ_LEN];
int read_lens[NUM_READS];

void generate_genome(int len) {
    srand(time(NULL));
    for (int i = 0; i < len; i++) {
        genome[i] = rand() % 4 + 'A';
    }
    genome[len] = '\0';
}

void generate_reads() {
    int max_read_len = MAX_READ_LEN;
    for (int i = 0; i < NUM_READS; i++) {
        int len = rand() % max_read_len + 1;
        reads[i][0] = '>';
        strncat(reads[i], "read", len - 1);
        reads[i][len - 1] = '\0';
        read_lens[i] = len;
    }
}

void print_genome() {
    for (int i = 0; i < strlen(genome); i++) {
        printf("%c", genome[i]);
    }
    printf("\n");
}

void print_reads() {
    for (int i = 0; i < NUM_READS; i++) {
        printf("%s\n", reads[i]);
    }
}

int main() {
    generate_genome(MAX_SEQ_LEN);
    generate_reads();
    print_genome();
    print_reads();

    return 0;
}