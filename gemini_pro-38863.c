//GEMINI-pro DATASET v1.0 Category: Cat Language Translator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATS 100
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char breed[MAX_NAME_LENGTH];
    char color[MAX_NAME_LENGTH];
    char personality[MAX_NAME_LENGTH];
} Cat;

Cat cats[MAX_CATS];
int num_cats = 0;

void add_cat(char *name, int age, char *breed, char *color, char *personality) {
    if (num_cats >= MAX_CATS) {
        printf("Error: Too many cats!\n");
        return;
    }

    strcpy(cats[num_cats].name, name);
    cats[num_cats].age = age;
    strcpy(cats[num_cats].breed, breed);
    strcpy(cats[num_cats].color, color);
    strcpy(cats[num_cats].personality, personality);

    num_cats++;
}

void print_cats() {
    for (int i = 0; i < num_cats; i++) {
        printf("Name: %s\n", cats[i].name);
        printf("Age: %d\n", cats[i].age);
        printf("Breed: %s\n", cats[i].breed);
        printf("Color: %s\n", cats[i].color);
        printf("Personality: %s\n\n", cats[i].personality);
    }
}

int main() {
    add_cat("Fluffy", 1, "Tabby", "Orange", "Friendly");
    add_cat("Whiskers", 2, "Siamese", "Black", "Independent");
    add_cat("Mittens", 3, "Persian", "White", "Playful");
    add_cat("Patches", 4, "Calico", "Multicolored", "Mischievous");
    add_cat("Smokey", 5, "Maine Coon", "Gray", "Affectionate");

    print_cats();

    return 0;
}