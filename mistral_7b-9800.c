//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_DNA_LENGTH 1000
#define NUM_HAPPY_DNA 5
#define HAPPY_DNA_LENGTH 10

typedef struct {
    char dna[HAPPY_DNA_LENGTH + 1];
} HappyDna;

void generate_random_dna(HappyDna *happy_dna);
void print_happy_dna(const HappyDna *happy_dna);
void compare_happy_dna(const HappyDna *happy_dna1, const HappyDna *happy_dna2);

int main() {
    srand(time(NULL));
    HappyDna happy_dna[NUM_HAPPY_DNA];

    for (int i = 0; i < NUM_HAPPY_DNA; i++) {
        generate_random_dna(&happy_dna[i]);
        printf("Happy DNA %d: ", i + 1);
        print_happy_dna(&happy_dna[i]);
        for (int j = 0; j < NUM_HAPPY_DNA; j++) {
            if (i != j) {
                generate_random_dna(&happy_dna[j]);
                printf("\nComparing Happy DNA %d and Happy DNA %d: ", i + 1, j + 1);
                compare_happy_dna(&happy_dna[i], &happy_dna[j]);
            }
        }
    }

    return 0;
}

void generate_random_dna(HappyDna *happy_dna) {
    for (int i = 0; i < HAPPY_DNA_LENGTH; i++) {
        happy_dna->dna[i] = rand() % 4 + 'A';
    }
    happy_dna->dna[HAPPY_DNA_LENGTH] = '\0';
}

void print_happy_dna(const HappyDna *happy_dna) {
    for (int i = 0; i < HAPPY_DNA_LENGTH; i++) {
        printf("%c", happy_dna->dna[i]);
    }
    printf("\n");
}

void compare_happy_dna(const HappyDna *happy_dna1, const HappyDna *happy_dna2) {
    int match_count = 0;
    for (int i = 0; i < HAPPY_DNA_LENGTH && happy_dna1->dna[i] != '\0' && happy_dna2->dna[i] != '\0'; i++) {
        if (happy_dna1->dna[i] == happy_dna2->dna[i]) {
            match_count++;
        }
    }

    double similarity_percentage = (double) match_count / HAPPY_DNA_LENGTH * 100;
    printf("Similarity percentage: %.2f%%\n", similarity_percentage);
}