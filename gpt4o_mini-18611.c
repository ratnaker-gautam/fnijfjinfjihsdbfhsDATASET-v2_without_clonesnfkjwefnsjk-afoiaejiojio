//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_METADATA_LENGTH 256

typedef struct {
    char filename[MAX_METADATA_LENGTH];
    char author[MAX_METADATA_LENGTH];
    char creationDate[MAX_METADATA_LENGTH];
    char description[MAX_METADATA_LENGTH];
} Metadata;

void extract_metadata(const char *filename, Metadata *metadata) {
    // This is a placeholder for actual metadata extraction logic
    // Here, we'll just simulate some metadata for demonstration
    strncpy(metadata->filename, filename, MAX_METADATA_LENGTH);
    snprintf(metadata->author, MAX_METADATA_LENGTH, "Author of %s", filename);
    snprintf(metadata->creationDate, MAX_METADATA_LENGTH, "2023-10-01");
    snprintf(metadata->description, MAX_METADATA_LENGTH, "Description for file %s", filename);
}

void print_metadata(Metadata *metadata) {
    printf("Filename: %s\n", metadata->filename);
    printf("Author: %s\n", metadata->author);
    printf("Creation Date: %s\n", metadata->creationDate);
    printf("Description: %s\n", metadata->description);
}

void read_file_list(const char *file_list_name, char files[MAX_FILES][MAX_METADATA_LENGTH], int *file_count) {
    FILE *file_list = fopen(file_list_name, "r");
    if (file_list == NULL) {
        printf("Could not open file list: %s\n", file_list_name);
        exit(EXIT_FAILURE);
    }

    *file_count = 0;
    while (fgets(files[*file_count], MAX_METADATA_LENGTH, file_list) != NULL) {
        // Remove the newline character
        files[*file_count][strcspn(files[*file_count], "\n")] = '\0';
        (*file_count)++;
    }

    fclose(file_list);
}

void write_metadata_to_csv(Metadata *metadata_array, int file_count, const char *output_filename) {
    FILE *csv_file = fopen(output_filename, "w");
    if (csv_file == NULL) {
        printf("Could not open output file: %s\n", output_filename);
        exit(EXIT_FAILURE);
    }

    fprintf(csv_file, "Filename,Author,Creation Date,Description\n");
    for (int i = 0; i < file_count; i++) {
        fprintf(csv_file, "%s,%s,%s,%s\n",
                metadata_array[i].filename,
                metadata_array[i].author,
                metadata_array[i].creationDate,
                metadata_array[i].description);
    }

    fclose(csv_file);
}

int main(int argc, char *argv[]) {
    char files[MAX_FILES][MAX_METADATA_LENGTH];
    int file_count = 0;

    if (argc != 3) {
        printf("Usage: %s <file_list.txt> <output_metadata.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    read_file_list(argv[1], files, &file_count);

    Metadata metadata_array[MAX_FILES];

    for (int i = 0; i < file_count; i++) {
        printf("Extracting metadata for: %s\n", files[i]);
        extract_metadata(files[i], &metadata_array[i]);
    }

    write_metadata_to_csv(metadata_array, file_count, argv[2]);

    printf("Metadata extraction complete! Data written to %s\n", argv[2]);

    return EXIT_SUCCESS;
}