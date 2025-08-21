//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100

// Structure to represent a DNA sequence
typedef struct {
    char sequence[MAX_ARRAY_SIZE];
    int length;
} dna_sequence;

// Function to sort DNA sequences based on their GC content
int gc_content(dna_sequence *seq) {
    int gc_count = 0;
    int cnt = 0;
    for (int i = 0; i < seq->length; i++) {
        if (seq->sequence[i] == 'G' || seq->sequence[i] == 'C') {
            gc_count++;
        }
        cnt++;
    }
    return (gc_count * 100) / cnt;
}

// Function to sort DNA sequences based on their GC content
void sort_dna(dna_sequence *arr, int size) {
    int i, j, temp;
    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - i - 1; j++) {
            if (gc_content(arr + j) > gc_content(arr + j + 1)) {
                temp = arr[j].length;
                arr[j].length = arr[j + 1].length;
                arr[j + 1].length = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int num_seq = 5;
    dna_sequence seq[num_seq];
    for (int i = 0; i < num_seq; i++) {
        seq[i].length = rand() % 100 + 1;
        for (int j = 0; j < seq[i].length; j++) {
            seq[i].sequence[j] = 'A' + (rand() % 4);
        }
    }
    sort_dna(seq, num_seq);
    for (int i = 0; i < num_seq; i++) {
        printf("%s\n", seq[i].sequence);
    }
    return 0;
}