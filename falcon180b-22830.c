//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 100
#define MAX_ALPHABET_SIZE 26
#define MAX_NUM_SEQUENCES 100

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int length;
} Sequence;

typedef struct {
    Sequence *sequences;
    int num_sequences;
} SequenceCollection;

void generate_random_sequence(Sequence *sequence) {
    srand(time(NULL));
    for (int i = 0; i < MAX_SEQUENCE_LENGTH; i++) {
        sequence->sequence[i] = 'A' + rand() % MAX_ALPHABET_SIZE;
    }
    sequence->length = MAX_SEQUENCE_LENGTH;
}

void print_sequence(Sequence *sequence) {
    printf("Sequence: %s\n", sequence->sequence);
    printf("Length: %d\n", sequence->length);
}

void add_sequence(SequenceCollection *collection, Sequence *sequence) {
    if (collection->num_sequences >= MAX_NUM_SEQUENCES) {
        printf("Error: Maximum number of sequences reached.\n");
        return;
    }
    collection->sequences[collection->num_sequences] = *sequence;
    collection->num_sequences++;
}

void print_collection(SequenceCollection *collection) {
    for (int i = 0; i < collection->num_sequences; i++) {
        print_sequence(&collection->sequences[i]);
    }
}

int main() {
    SequenceCollection collection;
    collection.num_sequences = 0;

    int choice;
    do {
        printf("1. Generate a random sequence\n");
        printf("2. Print all sequences\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Generate a random sequence
                Sequence sequence;
                generate_random_sequence(&sequence);
                add_sequence(&collection, &sequence);
                break;
            case 2:
                // Print all sequences
                print_collection(&collection);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}