//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_METADATA_SIZE 1024

struct metadata_header {
    uint32_t magic;
    uint32_t size;
};

struct metadata_entry {
    uint32_t type;
    uint32_t size;
    char data[0];
};

struct metadata_info {
    struct metadata_header header;
    struct metadata_entry entries[];
};

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("fopen");
        return 1;
    }

    // read in the header
    struct metadata_header header;
    fread(&header, sizeof(header), 1, fp);

    // check the magic number
    if (header.magic != 0x4D444154) {
        fprintf(stderr, "Invalid metadata file\n");
        fclose(fp);
        return 1;
    }

    // allocate memory for the metadata info
    struct metadata_info *info = malloc(sizeof(struct metadata_info) + header.size);
    if (!info) {
        perror("malloc");
        fclose(fp);
        return 1;
    }

    // read in the rest of the metadata
    fread(info->entries, header.size, 1, fp);

    // close the file
    fclose(fp);

    // print out the metadata info
    for (int i = 0; i < header.size / sizeof(struct metadata_entry); i++) {
        printf("Type: %u\n", info->entries[i].type);
        printf("Size: %u\n", info->entries[i].size);
        printf("Data: %s\n\n", info->entries[i].data);
    }

    // free the memory allocated for the metadata info
    free(info);

    return 0;
}