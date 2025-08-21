//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_CANDIDATES 20
#define MAX_ATTRIBUTES 5
#define MAX_VALUES 100

typedef struct {
    char name[50];
    int scores[MAX_ATTRIBUTES];
    int num_attributes;
} Candidate;

typedef struct {
    char attribute_name[50];
    int num_values;
    int values[MAX_VALUES];
} Attribute;

void generate_random_candidates(Candidate candidates[], int num_candidates) {
    srand(time(0));
    for (int i = 0; i < num_candidates; i++) {
        candidates[i].num_attributes = rand() % MAX_ATTRIBUTES + 1;
        for (int j = 0; j < candidates[i].num_attributes; j++) {
            candidates[i].scores[j] = rand() % MAX_VALUES;
        }
        sprintf(candidates[i].name, "Candidate %d", i + 1);
    }
}

void generate_random_attributes(Attribute attributes[], int num_attributes) {
    srand(time(0));
    for (int i = 0; i < num_attributes; i++) {
        attributes[i].num_values = rand() % MAX_VALUES + 1;
        for (int j = 0; j < attributes[i].num_values; j++) {
            attributes[i].values[j] = rand() % MAX_VALUES;
        }
        sprintf(attributes[i].attribute_name, "Attribute %d", i + 1);
    }
}

int compare_candidates(Candidate* c1, Candidate* c2) {
    for (int i = 0; i < c1->num_attributes; i++) {
        if (c1->scores[i] > c2->scores[i]) {
            return 1;
        } else if (c1->scores[i] < c2->scores[i]) {
            return -1;
        }
    }
    return 0;
}

void print_candidates(Candidate candidates[], int num_candidates) {
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: ", candidates[i].name);
        for (int j = 0; j < candidates[i].num_attributes; j++) {
            printf("%d ", candidates[i].scores[j]);
        }
        printf("\n");
    }
}

void print_attributes(Attribute attributes[], int num_attributes) {
    for (int i = 0; i < num_attributes; i++) {
        printf("%s: ", attributes[i].attribute_name);
        for (int j = 0; j < attributes[i].num_values; j++) {
            printf("%d ", attributes[i].values[j]);
        }
        printf("\n");
    }
}

int main() {
    Candidate candidates[MAX_CANDIDATES];
    Attribute attributes[MAX_ATTRIBUTES];

    int num_candidates = rand() % MAX_CANDIDATES + 1;
    int num_attributes = rand() % MAX_ATTRIBUTES + 1;

    generate_random_candidates(candidates, num_candidates);
    generate_random_attributes(attributes, num_attributes);

    qsort(candidates, num_candidates, sizeof(Candidate), compare_candidates);

    printf("Candidates:\n");
    print_candidates(candidates, num_candidates);

    printf("\nAttributes:\n");
    print_attributes(attributes, num_attributes);

    return 0;
}