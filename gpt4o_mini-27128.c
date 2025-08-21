//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_METADATA_LENGTH 256

typedef struct {
    char filename[MAX_METADATA_LENGTH];
    char author[MAX_METADATA_LENGTH];
    char description[MAX_METADATA_LENGTH];
    char date_created[MAX_METADATA_LENGTH];
    char date_modified[MAX_METADATA_LENGTH];
} FileMetadata;

typedef struct {
    FileMetadata files[MAX_FILES];
    int count;
} MetadataDatabase;

void initialize_database(MetadataDatabase *db) {
    db->count = 0;
}

void add_file_metadata(MetadataDatabase *db, const char *filename, const char *author,
                       const char *description, const char *date_created,
                       const char *date_modified) {
    if (db->count < MAX_FILES) {
        strcpy(db->files[db->count].filename, filename);
        strcpy(db->files[db->count].author, author);
        strcpy(db->files[db->count].description, description);
        strcpy(db->files[db->count].date_created, date_created);
        strcpy(db->files[db->count].date_modified, date_modified);
        db->count++;
    } else {
        fprintf(stderr, "Database is full, cannot add more files.\n");
    }
}

void print_metadata(const MetadataDatabase *db) {
    for (int i = 0; i < db->count; i++) {
        printf("File Name: %s\n", db->files[i].filename);
        printf("Author: %s\n", db->files[i].author);
        printf("Description: %s\n", db->files[i].description);
        printf("Date Created: %s\n", db->files[i].date_created);
        printf("Date Modified: %s\n", db->files[i].date_modified);
        printf("-----------------------------\n");
    }
}

void save_metadata_to_file(const MetadataDatabase *db, const char *output_file) {
    FILE *file = fopen(output_file, "w");
    if (file == NULL) {
        perror("Unable to open output file");
        return;
    }

    for (int i = 0; i < db->count; i++) {
        fprintf(file, "File Name: %s\n", db->files[i].filename);
        fprintf(file, "Author: %s\n", db->files[i].author);
        fprintf(file, "Description: %s\n", db->files[i].description);
        fprintf(file, "Date Created: %s\n", db->files[i].date_created);
        fprintf(file, "Date Modified: %s\n", db->files[i].date_modified);
        fprintf(file, "-----------------------------\n");
    }

    fclose(file);
}

void load_metadata_from_file(MetadataDatabase *db, const char *input_file) {
    FILE *file = fopen(input_file, "r");
    if (file == NULL) {
        perror("Unable to open input file");
        return;
    }

    char line[MAX_METADATA_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "File Name:", 10) == 0) {
            char filename[MAX_METADATA_LENGTH];
            sscanf(line + 10, "%s", filename);
            
            char author[MAX_METADATA_LENGTH], description[MAX_METADATA_LENGTH];
            char date_created[MAX_METADATA_LENGTH], date_modified[MAX_METADATA_LENGTH];
            
            // Read additional lines for metadata
            fgets(line, sizeof(line), file); sscanf(line, "Author: %s", author);
            fgets(line, sizeof(line), file); sscanf(line, "Description: %s", description);
            fgets(line, sizeof(line), file); sscanf(line, "Date Created: %s", date_created);
            fgets(line, sizeof(line), file); sscanf(line, "Date Modified: %s", date_modified);
            
            add_file_metadata(db, filename, author, description, date_created, date_modified);
        }
    }

    fclose(file);
}

void clean_database(MetadataDatabase *db) {
    db->count = 0; // Reset count to delete all records
}

int main(int argc, char *argv[]) {
    MetadataDatabase metadata_db;
    initialize_database(&metadata_db);
    
    // Sample data
    add_file_metadata(&metadata_db, "file1.txt", "Alice", "First file", "2023-01-01", "2023-01-05");
    add_file_metadata(&metadata_db, "file2.txt", "Bob", "Second file", "2023-02-10", "2023-02-15");
    
    // Save to a file
    save_metadata_to_file(&metadata_db, "metadata.txt");

    // Clear the database and load new data
    clean_database(&metadata_db);
    load_metadata_from_file(&metadata_db, "metadata.txt");
    
    // Print loaded metadata
    print_metadata(&metadata_db);
    return 0;
}