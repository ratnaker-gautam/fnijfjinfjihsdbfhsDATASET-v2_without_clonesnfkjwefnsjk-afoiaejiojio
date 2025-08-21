//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} element_t;

element_t elements[MAX_ELEMENTS];
int num_elements = 0;

void start_element(char* name) {
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: Too many elements\n");
        exit(1);
    }
    strncpy(elements[num_elements].name, name, MAX_NAME_LENGTH);
    num_elements++;
}

void add_element_value(char* value) {
    if (num_elements <= 0) {
        printf("Error: No element started\n");
        exit(1);
    }
    strncpy(elements[num_elements - 1].value, value, MAX_VALUE_LENGTH);
}

void end_element() {
    if (num_elements <= 0) {
        printf("Error: No element started\n");
        exit(1);
    }
    num_elements--;
}

int main() {
    char buffer[1024];
    int i = 0;
    while (fgets(buffer, sizeof(buffer), stdin)!= NULL) {
        i++;
        if (i == 1 && strncmp(buffer, "<?xml", 5)!= 0) {
            printf("Error: Invalid XML format\n");
            exit(1);
        }
        if (strncmp(buffer, "<", 1) == 0) {
            char* name = strtok(buffer, " ");
            if (name == NULL) {
                printf("Error: Invalid element name\n");
                exit(1);
            }
            start_element(name);
        } else if (strncmp(buffer, ">", 1) == 0) {
            end_element();
        } else if (strncmp(buffer, "=", 1) == 0) {
            char* value = strtok(buffer, " ");
            if (value == NULL) {
                printf("Error: Invalid element value\n");
                exit(1);
            }
            add_element_value(value);
        }
    }
    for (i = 0; i < num_elements; i++) {
        printf("Element %d:\n", i);
        printf("  Name: %s\n", elements[i].name);
        printf("  Value: %s\n\n", elements[i].value);
    }
    return 0;
}