//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

#define MAX_METADATA_SIZE 1024

typedef struct {
    uint32_t id;
    char name[64];
    char description[256];
} metadata_entry;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    fseek(fp, 0, SEEK_END);
    long filesize = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    if (filesize < MAX_METADATA_SIZE) {
        fprintf(stderr, "File is too small to contain metadata\n");
        fclose(fp);
        return EXIT_FAILURE;
    }

    char *metadata = malloc(MAX_METADATA_SIZE);
    if (!metadata) {
        perror("malloc");
        fclose(fp);
        return EXIT_FAILURE;
    }

    fseek(fp, -MAX_METADATA_SIZE, SEEK_END);
    fread(metadata, 1, MAX_METADATA_SIZE, fp);

    metadata_entry *entry = (metadata_entry *)metadata;

    printf("Metadata:\n");
    printf("  ID: %u\n", entry->id);
    printf("  Name: %s\n", entry->name);
    printf("  Description: %s\n", entry->description);

    free(metadata);
    fclose(fp);

    return EXIT_SUCCESS;
}