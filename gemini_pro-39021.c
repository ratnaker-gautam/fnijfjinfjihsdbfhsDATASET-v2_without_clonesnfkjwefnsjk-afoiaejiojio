//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SIGNATURE_OFFSET 0
#define SIGNATURE_SIZE 8
#define VERSION_OFFSET (SIGNATURE_OFFSET + SIGNATURE_SIZE)
#define VERSION_SIZE 4
#define HEADER_SIZE (VERSION_OFFSET + VERSION_SIZE)

typedef struct {
    uint8_t signature[SIGNATURE_SIZE];
    uint32_t version;
} header_t;

typedef struct {
    uint32_t offset;
    uint32_t length;
    char name[1024];
} file_entry_t;

typedef struct {
    header_t header;
    file_entry_t files[1024];
} data_recovery_t;

int main(int argc, char** argv) {
    if (argc != 2) {
        printf("Usage: %s <data file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE* file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    data_recovery_t data_recovery;
    if (fread(&data_recovery, sizeof(data_recovery), 1, file) != 1) {
        printf("Error reading header\n");
        fclose(file);
        return EXIT_FAILURE;
    }

    if (memcmp(data_recovery.header.signature, "DRREC", SIGNATURE_SIZE) != 0) {
        printf("Invalid file signature\n");
        fclose(file);
        return EXIT_FAILURE;
    }

    if (data_recovery.header.version != 1) {
        printf("Invalid file version\n");
        fclose(file);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < 1024; i++) {
        if (data_recovery.files[i].offset == 0) {
            break;
        }

        printf("File %d\n", i);
        printf("  Offset: %u\n", data_recovery.files[i].offset);
        printf("  Length: %u\n", data_recovery.files[i].length);
        printf("  Name: %s\n", data_recovery.files[i].name);
    }

    fclose(file);
    return EXIT_SUCCESS;
}