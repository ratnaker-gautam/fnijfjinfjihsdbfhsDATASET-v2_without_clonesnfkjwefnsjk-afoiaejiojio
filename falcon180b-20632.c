//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} element_t;

typedef struct {
    int num_elements;
    element_t elements[MAX_ELEMENTS];
} document_t;

void init_document(document_t* doc) {
    memset(doc, 0, sizeof(document_t));
}

int add_element(document_t* doc, const char* name, const char* value) {
    int i;
    for (i = 0; i < doc->num_elements; i++) {
        if (strcmp(doc->elements[i].name, name) == 0) {
            // Element with same name already exists, update its value
            strcpy(doc->elements[i].value, value);
            return i;
        }
    }
    if (doc->num_elements >= MAX_ELEMENTS) {
        // Maximum number of elements reached, cannot add more
        return -1;
    }
    // Add new element
    strcpy(doc->elements[doc->num_elements].name, name);
    strcpy(doc->elements[doc->num_elements].value, value);
    doc->num_elements++;
    return doc->num_elements - 1;
}

int main() {
    FILE* fp;
    char line[1024];
    document_t doc;
    init_document(&doc);
    fp = fopen("example.xml", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char* token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (strcmp(token, "<element") == 0) {
                // Start of element tag
                char* name = strtok(NULL, " \t\r\n");
                char* value = strtok(NULL, " \t\r\n");
                if (name!= NULL && value!= NULL) {
                    int index = add_element(&doc, name, value);
                    if (index >= 0) {
                        printf("Added element with name '%s' and value '%s' at index %d.\n", name, value, index);
                    }
                }
            } else if (strcmp(token, "</element") == 0) {
                // End of element tag
            }
            token = strtok(NULL, " \t\r\n");
        }
    }
    fclose(fp);
    return 0;
}