//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQ_LEN 1000000
#define MAX_NUM_SEQ 1000
#define MAX_NUM_THREADS 8

typedef struct {
    char *name;
    char *seq;
    int len;
} Sequence;

typedef struct {
    int start;
    int end;
} Range;

typedef struct {
    Sequence *seqs;
    int num_seqs;
    int *distances;
} AlignmentResult;

void *align_sequences(void *arg) {
    int thread_id = *(int *) arg;
    AlignmentResult *result = (AlignmentResult *) malloc(sizeof(AlignmentResult));
    result->seqs = (Sequence *) malloc(MAX_NUM_SEQ * sizeof(Sequence));
    result->num_seqs = 0;
    result->distances = (int *) malloc((MAX_NUM_SEQ - 1) * sizeof(int));

    for (int i = 0; i < MAX_NUM_SEQ; i++) {
        if (i % MAX_NUM_THREADS == thread_id) {
            result->seqs[result->num_seqs] = (Sequence) {
               .name = "seq" + i,
               .seq = (char *) malloc(MAX_SEQ_LEN * sizeof(char)),
               .len = rand() % MAX_SEQ_LEN + 1
            };
            srand(time(NULL) + i);
            for (int j = 0; j < result->seqs[result->num_seqs].len; j++) {
                result->seqs[result->num_seqs].seq[j] = 'A' + rand() % 4;
            }
            result->num_seqs++;
        }
    }

    for (int i = 0; i < result->num_seqs - 1; i++) {
        result->distances[i] = rand() % MAX_SEQ_LEN + 1;
    }

    return result;
}

int main() {
    srand(time(NULL));
    int num_threads = MAX_NUM_THREADS;
    pthread_t threads[MAX_NUM_THREADS];

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, align_sequences, (void *) i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}