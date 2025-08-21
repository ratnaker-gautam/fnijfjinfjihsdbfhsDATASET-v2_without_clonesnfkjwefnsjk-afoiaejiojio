//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000 // Maximum file size in bytes
#define MAX_FIELD_SIZE 1000 // Maximum field size in bytes

struct field_t {
    char name[MAX_FIELD_SIZE];
    char value[MAX_FIELD_SIZE];
};

struct metadata_t {
    int num_fields;
    struct field_t fields[MAX_FIELD_SIZE];
};

int read_file(const char *filename, char *buffer, int max_size) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        return 1;
    }

    int bytes_read = 0;
    int c;
    while ((c = fgetc(fp))!= EOF && bytes_read < max_size) {
        buffer[bytes_read++] = c;
    }

    fclose(fp);
    buffer[bytes_read] = '\0';

    return 0;
}

int parse_metadata(char *buffer, struct metadata_t *metadata) {
    char *token = strtok(buffer, ",");
    int num_fields = 0;

    while (token!= NULL) {
        if (num_fields >= MAX_FIELD_SIZE) {
            printf("Error: too many fields in metadata\n");
            return 1;
        }

        strncpy(metadata->fields[num_fields].name, token, MAX_FIELD_SIZE);
        strncpy(metadata->fields[num_fields].value, strtok(NULL, ","), MAX_FIELD_SIZE);

        num_fields++;
        token = strtok(NULL, ",");
    }

    metadata->num_fields = num_fields;

    return 0;
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char buffer[MAX_FILE_SIZE];
    if (read_file(argv[1], buffer, MAX_FILE_SIZE)!= 0) {
        return 1;
    }

    struct metadata_t metadata;
    if (parse_metadata(buffer, &metadata)!= 0) {
        return 1;
    }

    printf("Metadata:\n");
    for (int i = 0; i < metadata.num_fields; i++) {
        printf("Name: %s\nValue: %s\n\n", metadata.fields[i].name, metadata.fields[i].value);
    }

    return 0;
}