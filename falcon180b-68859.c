//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_BASE_TYPES 4

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int length;
} Sequence;

typedef struct {
    int frequency[MAX_BASE_TYPES];
    int total_bases;
} BaseFrequency;

void generate_random_sequence(Sequence* sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence->sequence[i] = 'A' + rand() % MAX_BASE_TYPES;
    }
    sequence->length = length;
}

void print_sequence(Sequence sequence) {
    printf("Sequence: %s\n", sequence.sequence);
    printf("Length: %d\n", sequence.length);
}

void calculate_base_frequency(Sequence sequence, BaseFrequency* base_frequency) {
    int total_bases = 0;
    for (int i = 0; i < sequence.length; i++) {
        base_frequency->frequency[sequence.sequence[i] - 'A']++;
        total_bases++;
    }
    base_frequency->total_bases = total_bases;
}

void print_base_frequency(BaseFrequency base_frequency) {
    printf("Base frequency:\n");
    for (int i = 0; i < MAX_BASE_TYPES; i++) {
        printf("%c: %.2f%%\n", 'A' + i, (float) base_frequency.frequency[i] / base_frequency.total_bases * 100.0);
    }
}

int main() {
    srand(time(NULL));

    Sequence sequence;
    generate_random_sequence(&sequence, 100);
    print_sequence(sequence);

    BaseFrequency base_frequency;
    calculate_base_frequency(sequence, &base_frequency);
    print_base_frequency(base_frequency);

    return 0;
}