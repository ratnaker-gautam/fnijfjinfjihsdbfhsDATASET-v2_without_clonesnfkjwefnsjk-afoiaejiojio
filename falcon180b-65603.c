//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024)

struct file_header {
    char magic[4];
    int version;
    int num_entries;
};

struct file_entry {
    int id;
    int offset;
    int size;
};

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }

    char buffer[MAX_FILE_SIZE];
    int bytes_read = fread(buffer, 1, MAX_FILE_SIZE, fp);
    if (bytes_read <= 0) {
        printf("Error: Could not read file '%s'\n", argv[1]);
        fclose(fp);
        return 1;
    }

    struct file_header *header = (struct file_header *)buffer;
    if (strncmp(header->magic, "CDFR", 4)!= 0) {
        printf("Error: Invalid file format\n");
        fclose(fp);
        return 1;
    }

    int num_entries = header->num_entries;
    struct file_entry *entries = (struct file_entry *)(buffer + sizeof(struct file_header));

    for (int i = 0; i < num_entries; i++) {
        struct file_entry *entry = &entries[i];
        printf("Entry %d: ID = %d, Offset = %d, Size = %d\n", i, entry->id, entry->offset, entry->size);
    }

    fclose(fp);
    return 0;
}