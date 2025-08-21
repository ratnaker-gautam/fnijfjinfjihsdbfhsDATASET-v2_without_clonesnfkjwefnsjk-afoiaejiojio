//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_INDEXES 10
#define KEY_SIZE 20
#define VALUE_SIZE 100

typedef struct {
    char key[KEY_SIZE];
    int offset; // Offset in the file
} Index;

typedef struct {
    char key[KEY_SIZE];
    char value[VALUE_SIZE];
} Record;

typedef struct {
    Index indexes[MAX_INDEXES];
    int index_count;
} IndexTable;

FILE *db_file;
IndexTable index_table;

void init_db(const char *filename) {
    db_file = fopen(filename, "wb+");
    if (!db_file) {
        perror("Database file could not be created");
        exit(EXIT_FAILURE);
    }
    index_table.index_count = 0;
}

void add_record(const char *key, const char *value) {
    if (index_table.index_count >= MAX_INDEXES) {
        fprintf(stderr, "Index table full!");
        return;
    }

    Record record;
    strcpy(record.key, key);
    strcpy(record.value, value);

    // Write record to file
    fseek(db_file, 0, SEEK_END);
    int offset = ftell(db_file);
    fwrite(&record, sizeof(Record), 1, db_file);

    // Create index
    strcpy(index_table.indexes[index_table.index_count].key, key);
    index_table.indexes[index_table.index_count].offset = offset;
    index_table.index_count++;
}

void load_index() {
    fseek(db_file, 0, SEEK_SET);
    Record record;
    int count = 0;

    while (fread(&record, sizeof(Record), 1, db_file)) {
        add_record(record.key, record.value);
        count++;
    }
    
    printf("Loaded %d records.\n", count);
}

void search_record(const char *key) {
    for (int i = 0; i < index_table.index_count; i++) {
        if (strcmp(index_table.indexes[i].key, key) == 0) {
            // Record found
            Record record;
            fseek(db_file, index_table.indexes[i].offset, SEEK_SET);
            fread(&record, sizeof(Record), 1, db_file);
            printf("Found record: [%s] => [%s]\n", record.key, record.value);
            return;
        }
    }
    printf("Record with key [%s] not found.\n", key);
}

void display_all_records() {
    fseek(db_file, 0, SEEK_SET);
    Record record;
    int count = 0;

    while (fread(&record, sizeof(Record), 1, db_file)) {
        printf("Record %d: [%s] => [%s]\n", count++, record.key, record.value);
    }
}

void cleanup() {
    fclose(db_file);
}

int main() {
    const char *db_filename = "simple_db.dat";
    init_db(db_filename);

    add_record("name", "Alice");
    add_record("age", "30");
    add_record("country", "Wonderland");
    
    load_index(); // Populate the index table

    search_record("age");
    search_record("name");
    search_record("address"); // Not found

    printf("\nAll records:\n");
    display_all_records();

    cleanup(); // Clean up and close db file
    return 0;
}