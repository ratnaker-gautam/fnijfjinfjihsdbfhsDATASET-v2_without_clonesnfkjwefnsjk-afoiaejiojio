//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define MAX_RECORDS 100000
#define MAX_FIELDS 10
#define MAX_FIELD_SIZE 100

typedef struct {
    char *fields[MAX_FIELDS];
    int num_fields;
} record_t;

typedef struct node_t {
    record_t *record;
    struct node_t *next;
} node_t;

typedef struct index_t {
    char *field_name;
    node_t *head;
} index_t;

index_t *indexes[MAX_FIELDS];
int num_indexes = 0;

// Create a new record
record_t *record_new(int num_fields) {
    record_t *record = malloc(sizeof(record_t));
    record->num_fields = num_fields;
    for (int i = 0; i < num_fields; i++) {
        record->fields[i] = malloc(MAX_FIELD_SIZE);
    }
    return record;
}

// Free a record
void record_free(record_t *record) {
    for (int i = 0; i < record->num_fields; i++) {
        free(record->fields[i]);
    }
    free(record);
}

// Create a new node
node_t *node_new(record_t *record) {
    node_t *node = malloc(sizeof(node_t));
    node->record = record;
    node->next = NULL;
    return node;
}

// Free a node
void node_free(node_t *node) {
    free(node);
}

// Create a new index
index_t *index_new(char *field_name) {
    index_t *index = malloc(sizeof(index_t));
    index->field_name = field_name;
    index->head = NULL;
    return index;
}

// Free an index
void index_free(index_t *index) {
    node_t *current = index->head;
    while (current != NULL) {
        node_t *next = current->next;
        node_free(current);
        current = next;
    }
    free(index);
}

// Add a record to an index
void index_add(index_t *index, record_t *record) {
    node_t *node = node_new(record);
    node->next = index->head;
    index->head = node;
}

// Find a record in an index
record_t *index_find(index_t *index, char *value) {
    node_t *current = index->head;
    while (current != NULL) {
        if (strcmp(current->record->fields[0], value) == 0) {
            return current->record;
        }
        current = current->next;
    }
    return NULL;
}

// Create a new database
void database_new() {
    for (int i = 0; i < MAX_FIELDS; i++) {
        indexes[i] = NULL;
    }
    num_indexes = 0;
}

// Free a database
void database_free() {
    for (int i = 0; i < num_indexes; i++) {
        index_free(indexes[i]);
    }
    num_indexes = 0;
}

// Add a record to a database
void database_add(record_t *record) {
    for (int i = 0; i < record->num_fields; i++) {
        if (indexes[i] == NULL) {
            indexes[i] = index_new(record->fields[i]);
            num_indexes++;
        }
        index_add(indexes[i], record);
    }
}

// Find a record in a database
record_t *database_find(char *field_name, char *value) {
    for (int i = 0; i < num_indexes; i++) {
        if (strcmp(field_name, indexes[i]->field_name) == 0) {
            return index_find(indexes[i], value);
        }
    }
    return NULL;
}

// Print a database
void database_print() {
    for (int i = 0; i < num_indexes; i++) {
        node_t *current = indexes[i]->head;
        while (current != NULL) {
            for (int j = 0; j < current->record->num_fields; j++) {
                printf("%s ", current->record->fields[j]);
            }
            printf("\n");
            current = current->next;
        }
    }
}

int main() {
    // Create a new database
    database_new();

    // Add some records to the database
    record_t *record1 = record_new(2);
    record1->fields[0] = "John";
    record1->fields[1] = "Doe";
    database_add(record1);

    record_t *record2 = record_new(2);
    record2->fields[0] = "Jane";
    record2->fields[1] = "Doe";
    database_add(record2);

    record_t *record3 = record_new(2);
    record3->fields[0] = "John";
    record3->fields[1] = "Smith";
    database_add(record3);

    // Find a record in the database
    record_t *record = database_find("last_name", "Doe");
    if (record != NULL) {
        printf("Found record: ");
        for (int i = 0; i < record->num_fields; i++) {
            printf("%s ", record->fields[i]);
        }
        printf("\n");
    } else {
        printf("Record not found.\n");
    }

    // Print the database
    database_print();

    // Free the database
    database_free();

    return 0;
}