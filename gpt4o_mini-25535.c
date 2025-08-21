//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOVERS 100
#define MAX_INTERESTS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char interests[MAX_INTERESTS][MAX_NAME_LENGTH];
    int num_interests;
} Lover;

int calculateLoveScore(Lover a, Lover b) {
    int score = 0;
    for (int i = 0; i < a.num_interests; i++) {
        for (int j = 0; j < b.num_interests; j++) {
            if (strcmp(a.interests[i], b.interests[j]) == 0) {
                score++;
            }
        }
    }
    return score;
}

void displayLover(Lover lover) {
    printf("Name: %s\n", lover.name);
    printf("Interests: ");
    for (int i = 0; i < lover.num_interests; i++) {
        printf("%s", lover.interests[i]);
        if (i < lover.num_interests - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

void romanceAnalysis(Lover lovers[], int num_lovers) {
    printf("\n--- Romantic Analysis ---\n");
    for (int i = 0; i < num_lovers - 1; i++) {
        for (int j = i + 1; j < num_lovers; j++) {
            int score = calculateLoveScore(lovers[i], lovers[j]);
            printf("Love Score between %s and %s: %d\n", lovers[i].name, lovers[j].name, score);
        }
    }
}

int main() {
    Lover lovers[MAX_LOVERS];
    int num_lovers = 0;

    strcpy(lovers[num_lovers].name, "Juliet");
    lovers[num_lovers].num_interests = 3;
    strcpy(lovers[num_lovers].interests[0], "Poetry");
    strcpy(lovers[num_lovers].interests[1], "Sunset");
    strcpy(lovers[num_lovers].interests[2], "Dancing");
    num_lovers++;

    strcpy(lovers[num_lovers].name, "Romeo");
    lovers[num_lovers].num_interests = 3;
    strcpy(lovers[num_lovers].interests[0], "Poetry");
    strcpy(lovers[num_lovers].interests[1], "Music");
    strcpy(lovers[num_lovers].interests[2], "Moonlight");
    num_lovers++;

    strcpy(lovers[num_lovers].name, "Hermia");
    lovers[num_lovers].num_interests = 2;
    strcpy(lovers[num_lovers].interests[0], "Dancing");
    strcpy(lovers[num_lovers].interests[1], "Theater");
    num_lovers++;

    strcpy(lovers[num_lovers].name, "Lysander");
    lovers[num_lovers].num_interests = 3;
    strcpy(lovers[num_lovers].interests[0], "Theater");
    strcpy(lovers[num_lovers].interests[1], "Poetry");
    strcpy(lovers[num_lovers].interests[2], "Sunset");
    num_lovers++;

    printf("--- List of Lovers and Their Interests ---\n");
    for (int i = 0; i < num_lovers; i++) {
        displayLover(lovers[i]);
    }

    romanceAnalysis(lovers, num_lovers);

    return 0;
}