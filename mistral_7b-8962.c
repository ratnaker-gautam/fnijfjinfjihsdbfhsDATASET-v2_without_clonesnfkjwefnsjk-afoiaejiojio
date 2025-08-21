//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SEQUENCE_LENGTH 10
#define NUM_SEQUENCES 1000
#define SEQ_SIZE NUM_SEQUENCES * MAX_SEQUENCE_LENGTH

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int reference;
} sequence_t;

sequence_t sequences[NUM_SEQUENCES];
int sequence_count = 0;
char compressed_data[SEQ_SIZE + 1];
int data_index = 0;

int find_sequence(char *input, int length) {
    for (int i = 0; i < sequence_count; ++i) {
        if (strlen(sequences[i].sequence) == length && memcmp(input, sequences[i].sequence, length) == 0) {
            return sequences[i].reference;
        }
    }
    return -1;
}

void store_sequence(char *input, int length) {
    if (sequence_count == NUM_SEQUENCES) {
        printf("Error: Maximum number of sequences reached.\n");
        exit(EXIT_FAILURE);
    }

    strcpy(sequences[sequence_count].sequence, input);
    sequences[sequence_count++].reference = data_index;

    compressed_data[data_index++] = sequences[sequence_count - 1].reference;
}

void compress(char *input, int length) {
    int reference = find_sequence(input, length);

    if (reference != -1) {
        compressed_data[data_index++] = reference;
    } else {
        store_sequence(input, length);
        int seq_length = strlen(sequences[sequence_count - 1].sequence);
        memcpy(compressed_data + data_index, sequences[sequence_count - 1].sequence, seq_length);
        data_index += seq_length;
    }
}

int main() {
    char input[100];
    int input_length;

    while (fgets(input, sizeof(input), stdin) != NULL) {
        input_length = strlen(input);
        compress(input, input_length);
    }

    printf("Compressed data size: %d bytes\n", data_index);

    return 0;
}