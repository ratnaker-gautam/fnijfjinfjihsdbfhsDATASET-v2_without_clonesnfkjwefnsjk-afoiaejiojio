//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store metadata
struct Metadata {
    char *artist;
    char *title;
    char *album;
    int year;
    int track_number;
};

// Function to extract metadata from a given file path
struct Metadata *extract_metadata(const char *file_path) {
    // Open the file
    FILE *fp = fopen(file_path, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Read the first 1024 bytes of the file
    unsigned char buffer[1024];
    size_t bytes_read = fread(buffer, 1, 1024, fp);
    if (bytes_read != 1024) {
        perror("Error reading file");
        fclose(fp);
        return NULL;
    }

    // Check for the ID3v2 tag
    if (memcmp(buffer, "ID3", 3) != 0) {
        printf("No ID3v2 tag found\n");
        fclose(fp);
        return NULL;
    }

    // Get the size of the ID3v2 tag
    unsigned int tag_size = (buffer[6] << 21) | (buffer[7] << 14) | (buffer[8] << 7) | buffer[9];

    // Seek to the start of the ID3v2 tag
    fseek(fp, 10, SEEK_SET);

    // Read the ID3v2 tag
    unsigned char *tag_data = malloc(tag_size);
    fread(tag_data, 1, tag_size, fp);

    // Parse the ID3v2 tag
    struct Metadata *metadata = malloc(sizeof(struct Metadata));
    metadata->artist = NULL;
    metadata->title = NULL;
    metadata->album = NULL;
    metadata->year = 0;
    metadata->track_number = 0;

    unsigned int offset = 0;
    while (offset < tag_size) {
        // Get the frame header
        unsigned char frame_id[4];
        memcpy(frame_id, &tag_data[offset], 4);
        unsigned int frame_size = (tag_data[offset + 4] << 24) | (tag_data[offset + 5] << 16) | (tag_data[offset + 6] << 8) | tag_data[offset + 7];
        offset += 10;

        // Parse the frame data
        if (memcmp(frame_id, "TPE1", 4) == 0) {
            // Artist
            metadata->artist = malloc(frame_size + 1);
            memcpy(metadata->artist, &tag_data[offset], frame_size);
            metadata->artist[frame_size] = '\0';
        } else if (memcmp(frame_id, "TIT2", 4) == 0) {
            // Title
            metadata->title = malloc(frame_size + 1);
            memcpy(metadata->title, &tag_data[offset], frame_size);
            metadata->title[frame_size] = '\0';
        } else if (memcmp(frame_id, "TALB", 4) == 0) {
            // Album
            metadata->album = malloc(frame_size + 1);
            memcpy(metadata->album, &tag_data[offset], frame_size);
            metadata->album[frame_size] = '\0';
        } else if (memcmp(frame_id, "TYER", 4) == 0) {
            // Year
            metadata->year = (tag_data[offset] << 8) | tag_data[offset + 1];
        } else if (memcmp(frame_id, "TRCK", 4) == 0) {
            // Track number
            metadata->track_number = (tag_data[offset] << 8) | tag_data[offset + 1];
        }

        // Advance to the next frame
        offset += frame_size;
    }

    // Close the file
    fclose(fp);

    // Return the metadata
    return metadata;
}

// Function to print the metadata
void print_metadata(struct Metadata *metadata) {
    printf("Artist: %s\n", metadata->artist);
    printf("Title: %s\n", metadata->title);
    printf("Album: %s\n", metadata->album);
    printf("Year: %d\n", metadata->year);
    printf("Track number: %d\n", metadata->track_number);
}

// Main function
int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    // Extract metadata from the file
    struct Metadata *metadata = extract_metadata(argv[1]);
    if (metadata == NULL) {
        return 1;
    }

    // Print the metadata
    print_metadata(metadata);

    // Free the metadata
    free(metadata->artist);
    free(metadata->title);
    free(metadata->album);
    free(metadata);

    return 0;
}