//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a key or value
#define MAX_KEY_SIZE 256
#define MAX_VALUE_SIZE 1024

// Define the structure of a database entry
typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} entry_t;

// Define the structure of a database index
typedef struct {
    char key[MAX_KEY_SIZE];
    int offset;
} index_t;

// Create a new database entry
entry_t* create_entry(char* key, char* value) {
    entry_t* entry = malloc(sizeof(entry_t));
    if (entry == NULL) {
        return NULL;
    }

    strncpy(entry->key, key, MAX_KEY_SIZE);
    strncpy(entry->value, value, MAX_VALUE_SIZE);

    return entry;
}

// Create a new database index
index_t* create_index(char* key, int offset) {
    index_t* index = malloc(sizeof(index_t));
    if (index == NULL) {
        return NULL;
    }

    strncpy(index->key, key, MAX_KEY_SIZE);
    index->offset = offset;

    return index;
}

// Insert a new entry into the database
int insert_entry(entry_t* entry) {
    // Check if the entry is valid
    if (entry == NULL) {
        return -1;
    }

    // Open the database file
    FILE* database = fopen("database.dat", "a+");
    if (database == NULL) {
        return -1;
    }

    // Get the current file size
    fseek(database, 0, SEEK_END);
    int file_size = ftell(database);

    // Write the entry to the database file
    fwrite(entry, sizeof(entry_t), 1, database);

    // Create an index for the entry
    index_t* index = create_index(entry->key, file_size);
    if (index == NULL) {
        fclose(database);
        return -1;
    }

    // Write the index to the database file
    fwrite(index, sizeof(index_t), 1, database);

    // Close the database file
    fclose(database);

    return 0;
}

// Search for an entry in the database using an index
entry_t* search_entry(char* key) {
    // Open the database file
    FILE* database = fopen("database.dat", "r");
    if (database == NULL) {
        return NULL;
    }

    // Read the index for the key
    index_t index;
    fseek(database, -sizeof(index_t), SEEK_END);
    fread(&index, sizeof(index_t), 1, database);

    // Check if the index is valid
    if (strcmp(index.key, key) != 0) {
        fclose(database);
        return NULL;
    }

    // Seek to the entry in the database file
    fseek(database, index.offset, SEEK_SET);

    // Read the entry from the database file
    entry_t entry;
    fread(&entry, sizeof(entry_t), 1, database);

    // Close the database file
    fclose(database);

    return &entry;
}

// Delete an entry from the database
int delete_entry(char* key) {
    // Open the database file
    FILE* database = fopen("database.dat", "r+");
    if (database == NULL) {
        return -1;
    }

    // Read the index for the key
    index_t index;
    fseek(database, -sizeof(index_t), SEEK_END);
    fread(&index, sizeof(index_t), 1, database);

    // Check if the index is valid
    if (strcmp(index.key, key) != 0) {
        fclose(database);
        return -1;
    }

    // Seek to the entry in the database file
    fseek(database, index.offset, SEEK_SET);

    // Overwrite the entry with empty data
    entry_t empty_entry;
    memset(&empty_entry, 0, sizeof(entry_t));
    fwrite(&empty_entry, sizeof(entry_t), 1, database);

    // Truncate the database file
    ftruncate(fileno(database), ftell(database) - sizeof(index_t));

    // Close the database file
    fclose(database);

    return 0;
}

// Print the database
void print_database() {
    // Open the database file
    FILE* database = fopen("database.dat", "r");
    if (database == NULL) {
        return;
    }

    // Read the entries from the database file
    entry_t entry;
    while (fread(&entry, sizeof(entry_t), 1, database)) {
        printf("%s: %s\n", entry.key, entry.value);
    }

    // Close the database file
    fclose(database);
}

// Main function
int main() {
    // Create a new database entry
    entry_t* entry1 = create_entry("key1", "value1");
    entry_t* entry2 = create_entry("key2", "value2");
    entry_t* entry3 = create_entry("key3", "value3");

    // Insert the entries into the database
    insert_entry(entry1);
    insert_entry(entry2);
    insert_entry(entry3);

    // Search for an entry in the database using an index
    entry_t* entry4 = search_entry("key2");

    // Print the entry
    printf("%s: %s\n", entry4->key, entry4->value);

    // Delete an entry from the database
    delete_entry("key3");

    // Print the database
    print_database();

    return 0;
}