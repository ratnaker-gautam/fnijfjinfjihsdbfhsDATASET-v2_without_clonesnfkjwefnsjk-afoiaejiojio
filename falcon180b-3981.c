//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} element_t;

int num_elements = 0;
element_t elements[MAX_ELEMENTS];

void start_element(char* name) {
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: too many elements\n");
        exit(1);
    }
    strcpy(elements[num_elements].name, name);
    num_elements++;
}

void end_element() {
    if (num_elements <= 0) {
        printf("Error: unexpected end element\n");
        exit(1);
    }
    num_elements--;
}

void add_attribute(char* name, char* value) {
    if (num_elements <= 0) {
        printf("Error: no element to add attribute to\n");
        exit(1);
    }
    strcpy(elements[num_elements-1].name, name);
    strcpy(elements[num_elements-1].value, value);
}

void add_text(char* text) {
    if (num_elements <= 0) {
        printf("Error: no element to add text to\n");
        exit(1);
    }
    strcpy(elements[num_elements-1].value, text);
}

void print_element(int index) {
    printf("<%s>", elements[index].name);
    if (elements[index].value[0]!= '\0') {
        printf(" %s", elements[index].value);
    }
    printf("</%s>\n", elements[index].name);
}

int main() {
    start_element("root");
    start_element("child1");
    add_attribute("attr1", "value1");
    add_text("text1");
    end_element();
    start_element("child2");
    add_attribute("attr2", "value2");
    end_element();
    end_element();

    for (int i = 0; i < num_elements; i++) {
        print_element(i);
    }

    return 0;
}