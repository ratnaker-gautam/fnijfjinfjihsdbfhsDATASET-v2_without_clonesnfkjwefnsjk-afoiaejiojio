//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_ELEMENT_NAME_LEN 50
#define MAX_ELEMENT_VALUE_LEN 200

typedef struct {
    char name[MAX_ELEMENT_NAME_LEN];
    char value[MAX_ELEMENT_VALUE_LEN];
} Element;

int num_elements = 0;
Element elements[MAX_ELEMENTS];

void startElement(char* name) {
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: too many elements\n");
        exit(1);
    }
    strcpy(elements[num_elements].name, name);
    num_elements++;
}

void endElement() {
    if (num_elements <= 0) {
        printf("Error: no element found\n");
        exit(1);
    }
    num_elements--;
}

void addElementValue(char* value) {
    if (num_elements <= 0) {
        printf("Error: no element found\n");
        exit(1);
    }
    strcpy(elements[num_elements - 1].value, value);
}

void printElements() {
    printf("Elements:\n");
    for (int i = 0; i < num_elements; i++) {
        printf("Name: %s\nValue: %s\n", elements[i].name, elements[i].value);
    }
}

int main() {
    char buffer[1000];
    int len = 0;
    char* token;
    char* value = NULL;

    while (fgets(buffer + len, sizeof(buffer) - len, stdin)!= NULL) {
        len += strlen(buffer + len);
        if (len >= sizeof(buffer)) {
            printf("Error: input too long\n");
            exit(1);
        }
        buffer[len] = '\0';

        token = strtok(buffer, " \t\r\n<>");
        while (token!= NULL) {
            if (strcmp(token, "<") == 0) {
                startElement(value);
                value = NULL;
            } else if (strcmp(token, ">") == 0) {
                endElement();
            } else if (value == NULL) {
                startElement(token);
            } else {
                addElementValue(token);
            }
            token = strtok(NULL, " \t\r\n<>");
        }
    }

    printElements();

    return 0;
}