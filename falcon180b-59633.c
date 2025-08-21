//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512
#define MAX_FILE_SIZE 1048576

typedef struct {
    char name[16];
    int size;
    char data[MAX_FILE_SIZE];
} FILE_ENTRY;

FILE_ENTRY *read_directory(FILE *file) {
    FILE_ENTRY *entries = NULL;
    FILE_ENTRY entry;
    int count = 0;

    rewind(file);

    while (fread(&entry, sizeof(FILE_ENTRY), 1, file) == 1) {
        if (count >= MAX_FILE_SIZE / sizeof(FILE_ENTRY)) {
            break;
        }

        if (entry.size > 0) {
            entries = realloc(entries, sizeof(FILE_ENTRY) * ++count);
            entries[count - 1] = entry;
        }
    }

    return entries;
}

void write_directory(FILE *file, FILE_ENTRY *entries) {
    rewind(file);

    for (int i = 0; i < entries->size; i++) {
        fwrite(entries[i].data, entries[i].size, 1, file);
    }
}

int main() {
    char disk_image[MAX_FILE_SIZE];
    FILE *disk_file = fopen("disk.img", "rb");

    if (disk_file == NULL) {
        printf("Error: could not open disk image file.\n");
        return 1;
    }

    fread(disk_image, sizeof(char), MAX_FILE_SIZE, disk_file);
    fclose(disk_file);

    FILE_ENTRY *entries = read_directory(disk_file);

    if (entries == NULL) {
        printf("Error: could not read directory from disk image.\n");
        return 1;
    }

    printf("Recovered files:\n");
    for (int i = 0; i < entries->size; i++) {
        printf("%s (%d bytes)\n", entries[i].name, entries[i].size);
    }

    FILE *output_file = fopen("recovery.txt", "wb");

    if (output_file == NULL) {
        printf("Error: could not create output file.\n");
        return 1;
    }

    write_directory(output_file, entries);

    fclose(output_file);

    return 0;
}