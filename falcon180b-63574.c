//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_ALPHABET_SIZE 26

// Function to generate random DNA sequence
void generate_sequence(char* sequence, int length) {
    const char alphabet[] = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = alphabet[rand() % (sizeof(alphabet) - 1)];
    }
    sequence[length] = '\0';
}

// Function to simulate sequencing errors
void add_errors(char* sequence, int error_rate) {
    for (int i = 0; i < strlen(sequence); i++) {
        if (rand() % 100 < error_rate) {
            sequence[i] = rand() % 4 + 'A';
        }
    }
}

// Function to print sequence with mismatches highlighted
void print_sequence_with_mismatches(char* reference, char* query, int start, int end) {
    for (int i = start; i <= end; i++) {
        if (reference[i]!= query[i]) {
            printf("%c", '^');
        } else {
            printf("%c", reference[i]);
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    // Generate reference sequence
    char reference_sequence[MAX_SEQUENCE_LENGTH];
    generate_sequence(reference_sequence, MAX_SEQUENCE_LENGTH);
    printf("Reference sequence:\n%s\n", reference_sequence);

    // Simulate sequencing with errors
    int error_rate = 1; // 1% error rate
    char query_sequence[MAX_SEQUENCE_LENGTH];
    generate_sequence(query_sequence, MAX_SEQUENCE_LENGTH);
    add_errors(query_sequence, error_rate);
    printf("Query sequence with errors:\n%s\n", query_sequence);

    // Align query to reference and print mismatches
    int alignment[MAX_SEQUENCE_LENGTH];
    int query_pos = 0, reference_pos = 0;
    int score = 0;
    while (query_pos < strlen(query_sequence) || reference_pos < strlen(reference_sequence)) {
        if (query_sequence[query_pos] == reference_sequence[reference_pos]) {
            alignment[query_pos] = reference_pos;
            score++;
            query_pos++;
            reference_pos++;
        } else if (query_sequence[query_pos]!= '-') {
            query_pos++;
        } else {
            reference_pos++;
        }
    }
    int end_pos = query_pos - 1;
    print_sequence_with_mismatches(reference_sequence, query_sequence, 0, end_pos);

    return 0;
}