//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_GENome_SIZE 10000
#define ALPHABET_SIZE 4

typedef struct genome {
    char base;
    struct genome *next;
} Genome;

void read_base(Genome **head);
void process_base(Genome *genome, int *counts);

void sequencing_recursive(Genome *genome, int *counts, int depth) {
    if (genome == NULL) {
        return;
    }

    process_base(genome, counts);

    sequencing_recursive(genome->next, counts, depth + 1);
}

int main() {
    Genome *head = NULL;
    int counts[ALPHABET_SIZE] = {0};
    int depth = 0;

    char input[MAX_GENome_SIZE];

    printf("Enter genome sequence (Type '.' to stop):\n");

    while (fgets(input, sizeof(input), stdin) && input[0] != '.') {
        read_base(&head);
    }

    sequencing_recursive(head, counts, depth);

    printf("\nBase counts at each depth:\n");
    for (int i = 0; i < ALPHABET_SIZE; ++i) {
        printf("Base %c: %d\n", i + 'A', counts[i]);
    }

    freeGenomeList(head);

    return 0;
}

void read_base(Genome **head) {
    Genome *new_node = (Genome *)malloc(sizeof(Genome));

    if (new_node == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    new_node->base = toupper(getc(stdin));
    new_node->next = *head;
    *head = new_node;
}

void process_base(Genome *genome, int *counts) {
    genome->base -= 'A';
    counts[genome->base]++;
}

void freeGenomeList(Genome *head) {
    while (head != NULL) {
        Genome *temp = head;
        head = head->next;
        free(temp);
    }
}