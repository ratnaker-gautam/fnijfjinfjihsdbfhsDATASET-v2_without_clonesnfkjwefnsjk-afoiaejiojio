//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118 // Maximum number of elements in the periodic table
#define MAX_TRIES 5 // Maximum number of tries for the user

typedef struct {
    char name[30];
    char symbol[3];
    int atomic_number;
    int group;
    int period;
} element;

void init_elements(element elements[]) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].name[0] = '\0';
        elements[i].symbol[0] = '\0';
        elements[i].atomic_number = -1;
        elements[i].group = -1;
        elements[i].period = -1;
    }
}

void load_elements(element elements[]) {
    FILE *fp;
    char line[100];
    int i = 0;
    fp = fopen("elements.txt", "r");
    if (fp == NULL) {
        printf("Error opening elements file\n");
        exit(1);
    }
    while (fgets(line, sizeof(line), fp)!= NULL) {
        sscanf(line, "%s %s %d %d %d", elements[i].name, elements[i].symbol, &elements[i].atomic_number, &elements[i].group, &elements[i].period);
        i++;
    }
    fclose(fp);
}

int get_random_element() {
    return rand() % MAX_ELEMENTS;
}

int main() {
    srand(time(NULL));
    element elements[MAX_ELEMENTS];
    init_elements(elements);
    load_elements(elements);
    int tries = 0;
    while (tries < MAX_TRIES) {
        int random_element = get_random_element();
        printf("What is the name of element %s? ", elements[random_element].symbol);
        char name[30];
        scanf("%s", name);
        if (strcmp(name, elements[random_element].name) == 0) {
            printf("Correct!\n");
        } else {
            printf("Incorrect. The correct answer is %s.\n", elements[random_element].name);
        }
        tries++;
    }
    printf("Game over. Your final score is %d out of %d.\n", MAX_TRIES - tries, MAX_TRIES);
    return 0;
}