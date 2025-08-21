//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#pragma pack(push, 1)
typedef struct {
    uint16_t marker;
    uint16_t length;
} JPEGMarker;

typedef struct {
    uint16_t marker;
} JPEGHeader;

typedef struct {
    uint8_t precision;
    uint16_t height;
    uint16_t width;
    uint8_t n_components;
} SOF0Info;
#pragma pack(pop)

// Function to read a 16-bit big-endian value
uint16_t read_big_endian_16(FILE *file) {
    uint8_t bytes[2];
    fread(bytes, sizeof(uint8_t), 2, file);
    return (bytes[0] << 8) | bytes[1];
}

// Function to check if a specified marker is reached
int check_marker(FILE *file, uint16_t expected_marker) {
    JPEGMarker marker;
    fread(&marker, sizeof(JPEGMarker), 1, file);
    return (marker.marker == expected_marker);
}

// Function to extract SOF0, which contains width, height and other data
void extract_metadata(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    // Skip over the initial bytes of JPEG
    if (!check_marker(file, 0xFFD8)) {
        printf("Not a valid JPEG file.\n");
        fclose(file);
        return;
    }

    while (!feof(file)) {
        JPEGMarker marker;
        fread(&marker, sizeof(JPEGMarker), 1, file);
        if (marker.marker == 0xFFC0) { // SOF0 marker
            fread(&marker.length, 2, 1, file); // Read length of SOF0

            SOF0Info sof0;
            fread(&sof0, sizeof(SOF0Info) - 2, 1, file); // Read SOF info after length
            printf("Image Width: %d\n", ntohs(sof0.width));
            printf("Image Height: %d\n", ntohs(sof0.height));
            printf("Color Components: %d\n", sof0.n_components);
            break; // End of extraction
        } else {
            fseek(file, marker.length - 2, SEEK_CUR); // Skip to the next marker
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <JPEG file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    extract_metadata(argv[1]);
    return EXIT_SUCCESS;
}