//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: cheerful
#include <stdio.h>
#include <string.h>

#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN + 1];
    int age;
    float weight;
} Panda;

int main() {
    Panda cheerful_pandas[10];

    // Cheerful initialization
    strcpy(cheerful_pandas[0].name, "Happy-Feet");
    cheerful_pandas[0].age = 5;
    cheerful_pandas[0].weight = 50.5;

    strcpy(cheerful_pandas[1].name, "Bouncy-Buddy");
    cheerful_pandas[1].age = 3;
    cheerful_pandas[1].weight = 30.0;

    strcpy(cheerful_pandas[2].name, "Joy-Jumper");
    cheerful_pandas[2].age = 7;
    cheerful_pandas[2].weight = 65.1;

    // Fill the rest with cheerful names, ages, and weights
    for (int i = 3; i < 10; i++) {
        sprintf(cheerful_pandas[i].name, "Panda%d", i + 1);
        cheerful_pandas[i].age = 1 + rand() % 10;
        cheerful_pandas[i].weight = 40.0 + rand() % 30;
    }

    // Print initial information
    printf("Cheerful Pandas before weight gain:\n");
    printPandas(cheerful_pandas, 10);

    // Add 10 kg to each Panda's weight
    for (int i = 0; i < 10; i++) {
        addWeight(&cheerful_pandas[i]);
    }

    // Print updated information
    printf("\nCheerful Pandas after weight gain:\n");
    printPandas(cheerful_pandas, 10);

    return 0;
}

void printPandas(Panda pandas[], int size) {
    for (int i = 0; i < size; i++) {
        printf("\nName: %s\nAge: %d\nWeight: %.2f kg", pandas[i].name, pandas[i].age, pandas[i].weight);
    }
}

void addWeight(Panda* panda) {
    panda->weight += 10;
}