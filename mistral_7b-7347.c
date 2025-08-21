//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: calm
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#pragma pack(push, 1)
typedef struct {
    uint16_t type;
    uint32_t size;
} FileHeader;

typedef struct {
    uint16_t size;
    uint16_t reserved1;
    uint16_t reserved2;
    uint32_t offsetData;
} InfoHeader;

typedef struct {
    uint32_t magic;
    FileHeader fileHeader;
    InfoHeader infoHeader;
} BMPHeader;
#pragma pack(pop)

bool isBMP(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return false;
    }

    uint8_t header[2];
    size_t bytesRead = fread(header, sizeof(header), 1, file);
    if (bytesRead != 1) {
        perror("Error reading file");
        fclose(file);
        return false;
    }

    fclose(file);
    return (header[0] == 'B' && header[1] == 'M');
}

bool extractMetaData(const char *filename, char metadata[1024]) {
    if (!isBMP(filename)) {
        strcpy(metadata, "Invalid BMP file");
        return false;
    }

    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return false;
    }

    BMPHeader bmpHeader;
    size_t bytesRead = fread(&bmpHeader, sizeof(BMPHeader), 1, file);
    if (bytesRead != 1) {
        perror("Error reading file");
        fclose(file);
        return false;
    }

    snprintf(metadata, sizeof(metadata),
             "File size: %ld bytes\n"
             "Offset data: %ld bytes",
             bmpHeader.fileHeader.size,
             bmpHeader.infoHeader.offsetData);

    fclose(file);
    return true;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char metadata[1024] = {0};
    if (extractMetaData(argv[1], metadata)) {
        printf("%s\n", metadata);
    } else {
        perror("Error extracting metadata");
    }

    return 0;
}