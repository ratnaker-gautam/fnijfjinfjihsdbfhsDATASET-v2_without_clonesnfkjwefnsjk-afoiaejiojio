//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} element_t;

element_t elements[MAX_ELEMENTS];
int num_elements = 0;

void startElement(const char* name) {
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: Too many elements\n");
        return;
    }
    strcpy(elements[num_elements].name, name);
    num_elements++;
}

void addAttribute(const char* name, const char* value) {
    int i;
    for (i = 0; i < num_elements; i++) {
        if (strcmp(elements[i].name, name) == 0) {
            strcpy(elements[i].value, value);
            return;
        }
    }
    printf("Error: Element not found\n");
}

void endElement() {
    num_elements--;
}

void characters(const char* chars) {
    int i;
    for (i = 0; i < num_elements; i++) {
        if (strcmp(elements[i].name, "text") == 0) {
            strcat(elements[i].value, chars);
            break;
        }
    }
}

int main() {
    FILE* fp;
    char buffer[1024];
    int len;
    fp = fopen("example.xml", "r");
    if (fp == NULL) {
        printf("Error: File not found\n");
        return 1;
    }
    while ((len = fread(buffer, 1, 1024, fp)) > 0) {
        buffer[len] = '\0';
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[--len] = '\0';
        }
        printf("%.*s", len, buffer);
        fflush(stdout);
    }
    fclose(fp);
    return 0;
}