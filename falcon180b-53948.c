//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ELEMENTS 118

typedef struct {
    char symbol[3];
    char name;
    int atomic_number;
    char category[20];
} element;

element elements[MAX_ELEMENTS];

void initialize_elements() {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        strcpy(elements[i].symbol, "");
        elements[i].name = '\0';
        elements[i].atomic_number = 0;
        strcpy(elements[i].category, "");
    }
}

void read_elements_file(char* filename) {
    FILE* file;
    char line[100];
    int i = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        if (i >= MAX_ELEMENTS) {
            printf("Maximum number of elements reached.\n");
            break;
        }

        char* token = strtok(line, " \t\n\r\f\v");
        strcpy(elements[i].symbol, token);

        token = strtok(NULL, " \t\n\r\f\v");
        strcpy(elements[i].name, token);

        token = strtok(NULL, " \t\n\r\f\v");
        elements[i].atomic_number = atoi(token);

        token = strtok(NULL, " \t\n\r\f\v");
        strcpy(elements[i].category, token);

        i++;
    }

    fclose(file);
}

void print_elements() {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        if (elements[i].symbol[0]!= '\0') {
            printf("%-3s %-20s %d %s\n", elements[i].symbol, elements[i].name, elements[i].atomic_number, elements[i].category);
        }
    }
}

int main() {
    initialize_elements();
    read_elements_file("elements.txt");
    print_elements();

    return 0;
}