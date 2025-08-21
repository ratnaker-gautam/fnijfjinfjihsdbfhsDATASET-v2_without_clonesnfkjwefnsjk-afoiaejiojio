//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 100
#define MAX_ELEMENT_SIZE 100

typedef struct {
    char *name;
    char *value;
} element;

element elements[MAX_ELEMENTS];
int num_elements = 0;

char *get_token(char *str) {
    char *token = strtok(str, " ");
    while (token!= NULL && strlen(token) == 0) {
        token = strtok(NULL, " ");
    }
    return token;
}

void add_element(char *name, char *value) {
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: Maximum number of elements reached.\n");
        return;
    }
    elements[num_elements].name = strdup(name);
    elements[num_elements].value = strdup(value);
    num_elements++;
}

void print_elements() {
    for (int i = 0; i < num_elements; i++) {
        printf("<%s>%s</%s>\n", elements[i].name, elements[i].value, elements[i].name);
    }
}

int main() {
    FILE *file = fopen("example.xml", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    char line[MAX_ELEMENT_SIZE];
    while (fgets(line, MAX_ELEMENT_SIZE, file)!= NULL) {
        char *name = get_token(line);
        char *value = get_token(NULL);
        if (name == NULL || value == NULL) {
            printf("Error: Invalid element.\n");
            continue;
        }
        add_element(name, value);
    }
    fclose(file);
    print_elements();
    for (int i = 0; i < num_elements; i++) {
        free(elements[i].name);
        free(elements[i].value);
    }
    return 0;
}