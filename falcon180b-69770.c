//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 1000
#define MAX_NAME_LENGTH 100
#define MAX_VALUE_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} element_t;

typedef struct {
    int size;
    int capacity;
    element_t elements[MAX_ELEMENTS];
} vector_t;

void vector_init(vector_t* vector) {
    vector->size = 0;
    vector->capacity = MAX_ELEMENTS;
}

void vector_push_back(vector_t* vector, const char* name, const char* value) {
    if (vector->size == vector->capacity) {
        printf("Error: Vector is full.\n");
        return;
    }

    element_t element;
    strcpy(element.name, name);
    strcpy(element.value, value);

    vector->elements[vector->size++] = element;
}

void vector_print(const vector_t* vector) {
    for (int i = 0; i < vector->size; i++) {
        printf("Name: %s, Value: %s\n", vector->elements[i].name, vector->elements[i].value);
    }
}

int main() {
    FILE* file = fopen("example.xml", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[MAX_VALUE_LENGTH];
    char* token = NULL;
    int element_depth = 0;
    vector_t vector;

    vector_init(&vector);

    while (fgets(line, MAX_VALUE_LENGTH, file)!= NULL) {
        token = strtok(line, " \t\r\n");

        while (token!= NULL) {
            if (strcmp(token, "<") == 0) {
                element_depth++;
            } else if (strcmp(token, ">") == 0) {
                element_depth--;
            } else if (strcmp(token, "/") == 0 && element_depth > 0) {
                element_depth--;
            } else if (strcmp(token, "=") == 0) {
                char* name = strtok(NULL, " \t\r\n");
                char* value = strtok(NULL, " \t\r\n");

                if (name!= NULL && value!= NULL) {
                    vector_push_back(&vector, name, value);
                }
            }

            token = strtok(NULL, " \t\r\n");
        }
    }

    fclose(file);

    vector_print(&vector);

    return 0;
}