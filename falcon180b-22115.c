//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 118

struct element {
    char symbol[3];
    char name[20];
    int atomic_number;
    char category[10];
};

void init_elements(struct element* elements) {
    int i;
    for(i=0; i<SIZE; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].name[0] = '\0';
        elements[i].atomic_number = 0;
        elements[i].category[0] = '\0';
    }
}

void read_elements(struct element* elements, FILE* file) {
    char line[100];
    int i=0;
    while(fgets(line, sizeof(line), file)!= NULL) {
        sscanf(line, "%s %s %d %s", elements[i].symbol, elements[i].name, &(elements[i].atomic_number), elements[i].category);
        i++;
    }
}

void print_elements(struct element* elements) {
    int i;
    for(i=0; i<SIZE; i++) {
        if(elements[i].symbol[0]!= '\0') {
            printf("%-10s %-20s %d %-10s\n", elements[i].symbol, elements[i].name, elements[i].atomic_number, elements[i].category);
        }
    }
}

int main() {
    struct element elements[SIZE];
    init_elements(elements);
    FILE* file = fopen("elements.txt", "r");
    if(file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    read_elements(elements, file);
    fclose(file);
    int num_elements = 0;
    while(num_elements < SIZE && elements[num_elements].symbol[0]!= '\0') {
        num_elements++;
    }
    srand(time(NULL));
    int index = rand() % num_elements;
    printf("Welcome to the surrealist periodic table quiz!\n");
    printf("There are %d elements in the table.\n", num_elements);
    printf("Can you name the element with atomic number %d?\n", elements[index].atomic_number);
    char input[10];
    scanf("%s", input);
    if(strcmp(input, elements[index].symbol) == 0) {
        printf("Correct! The element is %s.\n", elements[index].name);
    } else {
        printf("Incorrect. The correct element is %s.\n", elements[index].name);
    }
    return 0;
}