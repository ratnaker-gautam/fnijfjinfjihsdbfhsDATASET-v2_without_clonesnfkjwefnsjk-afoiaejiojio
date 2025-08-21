//Gemma-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCES 1000
#define MAX_SEQUENCE_LENGTH 200

typedef struct Sequence {
    char* sequence;
    int length;
    struct Sequence* next;
} Sequence;

Sequence* createSequence(int length) {
    Sequence* sequence = malloc(sizeof(Sequence));
    sequence->sequence = malloc(length);
    sequence->length = length;
    sequence->next = NULL;
    return sequence;
}

void insertSequence(Sequence* sequence, char* sequence_data) {
    Sequence* new_sequence = createSequence(strlen(sequence_data));
    strcpy(new_sequence->sequence, sequence_data);
    new_sequence->next = sequence;
    sequence = new_sequence;
}

int main() {
    Sequence* head = NULL;
    int i;

    for (i = 0; i < MAX_SEQUENCES; i++) {
        insertSequence(head, "ACTGCGTACGTACTGCGTACGTACTGCGTACGTACTGCGTACGTACTGCGTACGTACTGCGTACGTACTGCGTACGTACTGCGTACGTACTGCGTACGTACTG");
    }

    time_t t = time(NULL);
    srand(t);

    for (i = 0; i < MAX_SEQUENCES; i++) {
        Sequence* sequence = head;
        char* new_sequence = malloc(MAX_SEQUENCE_LENGTH);
        int length = rand() % MAX_SEQUENCE_LENGTH;
        for (int j = 0; j < length; j++) {
            new_sequence[j] = sequence->sequence[rand() % sequence->length];
        }
        insertSequence(head, new_sequence);
    }

    return 0;
}