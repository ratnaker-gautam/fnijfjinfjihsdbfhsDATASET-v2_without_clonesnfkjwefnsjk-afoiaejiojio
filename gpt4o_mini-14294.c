//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#pragma pack(push, 1)
typedef struct {
    uint16_t marker; // 0xFFD8
    uint16_t length; // Length of the segment
} JPEGSegment;

typedef struct {
    uint16_t marker; // 0xFFE0 (APP0 marker)
    uint16_t length; // Length of this segment
    char identifier[5]; // "JFIF"
    uint8_t version[2]; // Version
    uint8_t units; // Density units
    uint16_t x_density; // Horizontal pixel density
    uint16_t y_density; // Vertical pixel density
    uint8_t x_thumb; // Thumbnail width
    uint8_t y_thumb; // Thumbnail height
} JFIFHeader;

typedef struct {
    uint16_t marker; // 0xFFC0 (Start of Frame marker)
    uint16_t length; // Length of this segment
    uint8_t precision; // Precision (bits per color component)
    uint16_t height; // Image Height
    uint16_t width; // Image Width
    uint8_t num_components; // Number of color components
} SOF0Header;
#pragma pack(pop)

void extract_metadata(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Could not open file");
        return;
    }

    JPEGSegment segment;
    fread(&segment, sizeof(segment), 1, file);

    if (segment.marker != 0xFFD8) {
        printf("Not a valid JPEG file.\n");
        fclose(file);
        return;
    }

    printf("Extracting metadata from: %s\n", filename);

    while (fread(&segment, sizeof(segment), 1, file) == 1) {
        switch (segment.marker) {
            case 0xFFC0:
                {
                    SOF0Header sof0;
                    fread(&sof0, sizeof(sof0) - sizeof(uint16_t), 1, file);
                    printf("Image Width: %d\n", ntohs(sof0.width));
                    printf("Image Height: %d\n", ntohs(sof0.height));
                }
                break;
                
            case 0xFFE0:
                {
                    JFIFHeader jfif;
                    fread(&jfif, sizeof(jfif) - sizeof(uint16_t), 1, file);
                    printf("JFIF Identifier: %s\n", jfif.identifier);
                    printf("Version: %d.%d\n", jfif.version[0], jfif.version[1]);
                    printf("Density: %d x %d\n", ntohs(jfif.x_density), ntohs(jfif.y_density));
                }
                break;

            default:
                fseek(file, ntohs(segment.length) - sizeof(segment), SEEK_CUR);
                break;
        }
    }

    fclose(file);
}

int main() {
    char filename[256];

    printf("Welcome to the JPEG Metadata Extractor!\n");
    printf("Enter the path of the JPEG file you want to analyze: ");
    scanf("%255s", filename);

    extract_metadata(filename);
    
    printf("Metadata extraction complete. Thank you!\n");
    return 0;
}