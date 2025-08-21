//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024 * 1024) // 1 GB

typedef struct {
    char magic[4];
    int version;
    int num_entries;
    struct entry {
        int offset;
        int length;
    } entries[1024];
} Directory;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    Directory dir;
    memset(&dir, 0, sizeof(Directory));

    fread(dir.magic, 1, 4, fp);
    if (strcmp(dir.magic, "DREC")!= 0) {
        printf("Invalid file format\n");
        fclose(fp);
        return 1;
    }

    fread(&dir.version, 4, 1, fp);
    fread(&dir.num_entries, 4, 1, fp);

    printf("File version: %d\n", dir.version);
    printf("Number of entries: %d\n", dir.num_entries);

    for (int i = 0; i < dir.num_entries; i++) {
        fread(&dir.entries[i].offset, 4, 1, fp);
        fread(&dir.entries[i].length, 4, 1, fp);

        printf("Entry %d: offset = %d, length = %d\n", i, dir.entries[i].offset, dir.entries[i].length);
    }

    fclose(fp);
    return 0;
}