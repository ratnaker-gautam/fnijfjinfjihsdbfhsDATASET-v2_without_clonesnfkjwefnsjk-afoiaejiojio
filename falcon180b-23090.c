//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 118
#define MAX_NAME_LENGTH 50
#define MAX_SYMBOL_LENGTH 3
#define MAX_ATOMIC_NUMBER_LENGTH 3
#define MAX_ATOMIC_WEIGHT_LENGTH 5
#define MAX_LINE_LENGTH 80

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    int atomic_number;
    char atomic_weight[MAX_ATOMIC_WEIGHT_LENGTH];
} element_t;

element_t elements[MAX_ELEMENTS];

void init_elements() {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].name[0] = '\0';
        elements[i].symbol[0] = '\0';
        elements[i].atomic_number = 0;
        elements[i].atomic_weight[0] = '\0';
    }
}

int read_elements(FILE *file) {
    char line[MAX_LINE_LENGTH];
    int count = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        if (count >= MAX_ELEMENTS) {
            printf("Error: Too many elements!\n");
            return 1;
        }
        char *name = strtok(line, " ");
        char *symbol = strtok(NULL, " ");
        int atomic_number = strtol(strtok(NULL, " "), NULL, 10);
        strcpy(elements[count].name, name);
        strcpy(elements[count].symbol, symbol);
        elements[count].atomic_number = atomic_number;
        count++;
    }
    return 0;
}

void print_elements() {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        if (elements[i].name[0] == '\0') {
            break;
        }
        printf("%s (%s) - Atomic Number: %d - Atomic Weight: %s\n", elements[i].name, elements[i].symbol, elements[i].atomic_number, elements[i].atomic_weight);
    }
}

int main() {
    init_elements();
    FILE *file = fopen("elements.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open elements.txt!\n");
        return 1;
    }
    int ret = read_elements(file);
    if (ret!= 0) {
        return ret;
    }
    print_elements();
    fclose(file);
    return 0;
}