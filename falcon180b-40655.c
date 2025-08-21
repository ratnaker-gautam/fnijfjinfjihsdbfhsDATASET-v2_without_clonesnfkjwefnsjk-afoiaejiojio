//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 1000
#define MAX_NAME_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} element_t;

int num_elements = 0;
element_t elements[MAX_ELEMENTS];

void start_element(char* name) {
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: Too many elements\n");
        exit(1);
    }

    strncpy(elements[num_elements].name, name, MAX_NAME_LENGTH);
    elements[num_elements].value[0] = '\0';
    num_elements++;
}

void end_element() {
    if (num_elements <= 0) {
        printf("Error: Mismatched end element\n");
        exit(1);
    }

    num_elements--;
}

void add_value(char* value) {
    if (num_elements <= 0) {
        printf("Error: No start element found\n");
        exit(1);
    }

    strncat(elements[num_elements - 1].value, value, MAX_VALUE_LENGTH - strlen(elements[num_elements - 1].value));
}

void print_elements() {
    for (int i = 0; i < num_elements; i++) {
        printf("Element: %s = %s\n", elements[i].name, elements[i].value);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        exit(1);
    }

    char buffer[MAX_VALUE_LENGTH];
    while (fgets(buffer, MAX_VALUE_LENGTH, file)!= NULL) {
        char* token = strtok(buffer, " ");
        while (token!= NULL) {
            if (strcmp(token, "<") == 0) {
                start_element(strtok(NULL, " "));
            } else if (strcmp(token, ">") == 0) {
                end_element();
            } else if (strcmp(token, "=") == 0) {
                add_value(strtok(NULL, " "));
            }

            token = strtok(NULL, " ");
        }
    }

    fclose(file);
    print_elements();

    return 0;
}