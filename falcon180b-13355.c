//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 100
#define MAX_VALUE_LEN 100

struct element {
    char name[MAX_VALUE_LEN];
    char value[MAX_VALUE_LEN];
};

int num_elements = 0;
struct element elements[MAX_ELEMENTS];

void start_element(char* name, char* value) {
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: Too many elements\n");
        return;
    }
    strcpy(elements[num_elements].name, name);
    strcpy(elements[num_elements].value, value);
    num_elements++;
}

int main() {
    FILE* file = fopen("example.xml", "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    char buffer[MAX_VALUE_LEN];
    int in_element = 0;
    while (fgets(buffer, MAX_VALUE_LEN, file)!= NULL) {
        char* token = strtok(buffer, " \t\n\r\f");
        while (token!= NULL) {
            if (in_element) {
                if (strcmp(token, ">") == 0) {
                    in_element = 0;
                } else if (strcmp(token, "=") == 0) {
                    start_element(elements[num_elements - 1].name, token + 1);
                } else {
                    printf("Error: Invalid XML\n");
                    return 1;
                }
            } else if (strcmp(token, "<") == 0) {
                in_element = 1;
            }
            token = strtok(NULL, " \t\n\r\f");
        }
    }

    fclose(file);

    printf("Number of elements: %d\n", num_elements);
    for (int i = 0; i < num_elements; i++) {
        printf("Element %d:\n", i);
        printf("  Name: %s\n", elements[i].name);
        printf("  Value: %s\n", elements[i].value);
    }

    return 0;
}