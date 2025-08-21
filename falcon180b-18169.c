//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 200

typedef struct element {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} Element;

Element elements[MAX_ELEMENTS];
int num_elements = 0;

void startElement(char *name, char *value) {
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: Maximum number of elements exceeded.\n");
        return;
    }

    strcpy(elements[num_elements].name, name);
    strcpy(elements[num_elements].value, value);

    num_elements++;
}

void endElement() {
    if (num_elements == 0) {
        printf("Error: Unexpected end element.\n");
        return;
    }

    num_elements--;
}

void characterData(char *data) {
    if (num_elements == 0) {
        printf("Error: Unexpected character data.\n");
        return;
    }

    strcat(elements[num_elements - 1].value, data);
}

int main() {
    startElement("root", "");

    startElement("child1", "value1");
    characterData(" additional data");
    endElement();

    startElement("child2", "value2");
    characterData(" more data");
    endElement();

    endElement();

    for (int i = 0; i < num_elements; i++) {
        printf("Element %d:\n", i + 1);
        printf("  Name: %s\n", elements[i].name);
        printf("  Value: %s\n\n", elements[i].value);
    }

    return 0;
}