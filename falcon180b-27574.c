//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_ALPHABET_SIZE 26
#define MAX_NUM_THREADS 4

// Define the structure of a thread
typedef struct {
    int id;
    char *sequence;
    int sequence_length;
} ThreadData;

// Function prototypes
void *generate_sequence(void *arg);
void print_sequence(char *sequence, int length);
int main() {
    srand(time(NULL));
    int num_threads = 2;
    pthread_t threads[MAX_NUM_THREADS];
    ThreadData data[MAX_NUM_THREADS];

    // Initialize thread data
    for (int i = 0; i < num_threads; i++) {
        data[i].id = i + 1;
        data[i].sequence = (char *) malloc(MAX_SEQUENCE_LENGTH * sizeof(char));
        data[i].sequence_length = rand() % MAX_SEQUENCE_LENGTH + 1;
    }

    // Create threads
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, generate_sequence, (void *) &data[i]);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

// Generate a random DNA sequence of given length
void *generate_sequence(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int length = data->sequence_length;
    char *sequence = data->sequence;

    // Initialize alphabet
    char alphabet[] = "ACGT";
    int num_elements = strlen(alphabet);

    // Generate sequence
    for (int i = 0; i < length; i++) {
        sequence[i] = alphabet[rand() % num_elements];
    }

    return NULL;
}

// Print a DNA sequence
void print_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        printf("%c", sequence[i]);
    }
    printf("\n");
}