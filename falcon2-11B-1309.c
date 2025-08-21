//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the data structure for the database
struct database {
    char name[100];
    int id;
    char address[100];
    float price;
};

// Define the hash table for the database
struct hash_table {
    struct database* entries[100];
};

// Define the hash function for the database
unsigned int hash(const char* key) {
    unsigned int hash = 5381;
    int c;
    while ((c = *key++)!= '\0') {
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }
    return hash;
}

// Initialize the database
void initialize_database(struct database* db, int size) {
    int i;
    for (i = 0; i < size; i++) {
        db[i].id = i;
        sprintf(db[i].name, "Book %d", i);
        sprintf(db[i].address, "Address %d", i);
        db[i].price = (float)i * 100.0;
    }
}

// Insert a record into the database
void insert_record(struct database* db, struct hash_table* table, int size) {
    unsigned int hash_value = hash(db->name);
    int index = hash_value % size;
    if (table->entries[index] == NULL) {
        table->entries[index] = db;
    } else {
        fprintf(stderr, "Record already exists\n");
    }
}

// Delete a record from the database
void delete_record(struct database* db, struct hash_table* table, int size) {
    unsigned int hash_value = hash(db->name);
    int index = hash_value % size;
    if (table->entries[index] == NULL) {
        fprintf(stderr, "Record does not exist\n");
    } else {
        table->entries[index] = NULL;
    }
}

// Search for a record in the database
struct database* search_record(struct database* db, struct hash_table* table, int size) {
    unsigned int hash_value = hash(db->name);
    int index = hash_value % size;
    if (table->entries[index] == NULL) {
        return NULL;
    } else {
        return table->entries[index];
    }
}

// Print the contents of the database
void print_database(struct database* db, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d. %s (%s)\n", i, db[i].name, db[i].address);
        printf("Price: $%.2f\n", db[i].price);
    }
}

int main() {
    int size = 10;
    struct database db[size];
    struct hash_table table[size];

    for (int i = 0; i < size; i++) {
        initialize_database(db + i, size);
        insert_record(db + i, table + i, size);
    }

    print_database(db, size);

    for (int i = 0; i < size; i++) {
        delete_record(db + i, table + i, size);
    }

    print_database(db, size);

    return 0;
}