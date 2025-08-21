//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_LENGTH 100
#define ID3_TAG_SIZE 10
#define ID3_FRAME_HEADER_SIZE 10
#define ID3_FRAME_SIZE 10

typedef struct {
    char title[MAX_METADATA_LENGTH];
    char artist[MAX_METADATA_LENGTH];
    char album[MAX_METADATA_LENGTH];
    char year[MAX_METADATA_LENGTH];
} Metadata;

void extract_metadata(FILE *file, Metadata *metadata) {
    unsigned char id3_tag[ID3_TAG_SIZE];
    
    // Seek to the beginning of the file
    fseek(file, 0, SEEK_SET);
    
    // Read ID3 tag
    fread(id3_tag, sizeof(unsigned char), ID3_TAG_SIZE, file);
    
    // Check for ID3 tag (3 characters 'ID3')
    if (id3_tag[0] != 'I' || id3_tag[1] != 'D' || id3_tag[2] != '3') {
        fprintf(stderr, "No ID3 tag found.\n");
        return;
    }
    
    // Read metadata frames
    while (!feof(file)) {
        unsigned char frame_header[ID3_FRAME_HEADER_SIZE];
        if (fread(frame_header, sizeof(unsigned char), ID3_FRAME_HEADER_SIZE, file) != ID3_FRAME_HEADER_SIZE)
            break;

        // Extract frame details
        char frame_id[5];
        memcpy(frame_id, frame_header, 4);
        frame_id[4] = '\0';
        
        unsigned int frame_size = (frame_header[4] << 24) | (frame_header[5] << 16) | (frame_header[6] << 8) | frame_header[7];
        fseek(file, 2, SEEK_CUR); // Skip flags
        
        // Allocate memory for frame data
        unsigned char *frame_data = (unsigned char *)malloc(frame_size);
        fread(frame_data, sizeof(unsigned char), frame_size, file);
        
        // Extract specific frames
        if (strcmp(frame_id, "TIT2") == 0) { // Title
            strncpy(metadata->title, (char*)frame_data, frame_size);
            metadata->title[frame_size] = '\0';
        } else if (strcmp(frame_id, "TPE1") == 0) { // Artist
            strncpy(metadata->artist, (char*)frame_data, frame_size);
            metadata->artist[frame_size] = '\0';
        } else if (strcmp(frame_id, "TALB") == 0) { // Album
            strncpy(metadata->album, (char*)frame_data, frame_size);
            metadata->album[frame_size] = '\0';
        } else if (strcmp(frame_id, "TYER") == 0) { // Year
            strncpy(metadata->year, (char*)frame_data, frame_size);
            metadata->year[frame_size] = '\0';
        }
        
        // Clean up
        free(frame_data);
    }
}

void print_metadata(Metadata *metadata) {
    printf("Title: %s\n", metadata->title);
    printf("Artist: %s\n", metadata->artist);
    printf("Album: %s\n", metadata->album);
    printf("Year: %s\n", metadata->year);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path_to_mp3_file>\n", argv[0]);
        return 1;
    }

    // Open the MP3 file
    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Could not open file");
        return 1;
    }

    Metadata metadata;
    memset(&metadata, 0, sizeof(metadata)); // Initialize metadata

    // Extract metadata from the file
    extract_metadata(file, &metadata);

    // Print the extracted metadata
    print_metadata(&metadata);

    // Close the file
    fclose(file);
    return 0;
}