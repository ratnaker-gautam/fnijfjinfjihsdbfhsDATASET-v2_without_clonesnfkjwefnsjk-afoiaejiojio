//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 200

typedef struct {
    char *name;
    char *value;
} element_t;

element_t elements[MAX_ELEMENTS];
int num_elements = 0;

void add_element(char *name, char *value) {
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: too many elements\n");
        exit(1);
    }
    elements[num_elements].name = strdup(name);
    elements[num_elements].value = strdup(value);
    num_elements++;
}

int main() {
    FILE *file;
    char line[MAX_VALUE_LENGTH];
    char *token;
    char *name;
    char *value;
    int i;

    file = fopen("example.xml", "r");
    if (file == NULL) {
        printf("Error: could not open file\n");
        exit(1);
    }

    while (fgets(line, MAX_VALUE_LENGTH, file)!= NULL) {
        token = strtok(line, " \t\r\n");
        if (token == NULL) {
            continue;
        }
        name = token;
        token = strtok(NULL, " \t\r\n");
        if (token == NULL) {
            printf("Error: missing value\n");
            exit(1);
        }
        value = token;
        add_element(name, value);
    }

    fclose(file);

    printf("Element Name\tElement Value\n");
    for (i = 0; i < num_elements; i++) {
        printf("%s\t%s\n", elements[i].name, elements[i].value);
    }

    return 0;
}