//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_NUM_FIELDS 100
#define MAX_FIELD_LEN 100

typedef struct field {
    char name[MAX_NAME_LEN];
    char value[MAX_FIELD_LEN];
} Field;

typedef struct record {
    Field fields[MAX_NUM_FIELDS];
    int num_fields;
} Record;

typedef struct node {
    Record record;
    struct node* next;
} Node;

Node* root = NULL;

void add_record(char* data) {
    Record record;
    Field field;
    char* delimiter = ",";
    char* token = strtok(data, delimiter);
    int i = 0;

    while (token!= NULL) {
        strcpy(field.name, token);
        strcpy(field.value, "");
        strcat(field.value, "\0");
        record.fields[i] = field;
        i++;
        token = strtok(NULL, delimiter);
    }
    record.num_fields = i;

    Node* new_node = (Node*) malloc(sizeof(Node));
    new_node->record = record;
    new_node->next = NULL;

    if (root == NULL) {
        root = new_node;
    } else {
        Node* current = root;
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void search_record(char* search_value) {
    Node* current = root;

    while (current!= NULL) {
        Record record = current->record;
        int i = 0;

        while (i < record.num_fields) {
            Field field = record.fields[i];
            if (strcmp(field.value, search_value) == 0) {
                printf("Record found:\n");
                printf("Name: %s\n", field.name);
                printf("Value: %s\n", field.value);
                printf("\n");
                return;
            }
            i++;
        }
        current = current->next;
    }

    printf("Record not found.\n");
}

int main() {
    add_record("Name,Age,Gender\nJohn,25,Male\n");
    add_record("Name,Age,Gender\nJane,30,Female\n");
    add_record("Name,Age,Gender\nBob,40,Male\n");

    search_record("Bob");
    search_record("Jane");
    search_record("50");

    return 0;
}