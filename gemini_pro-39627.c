//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Metadata structure
typedef struct {
    char *title;
    char *artist;
    char *album;
    int year;
    int track_num;
} Metadata;

// Read a metadata value from a string
char *read_metadata(char *str, char *key) {
    char *start = strstr(str, key);
    if (start == NULL) {
        return NULL;
    }
    start += strlen(key);
    char *end = strchr(start, ';');
    if (end == NULL) {
        end = start + strlen(start);
    }
    char *value = malloc(end - start + 1);
    strncpy(value, start, end - start);
    value[end - start] = '\0';
    return value;
}

// Extract metadata from an ID3v2 tag
Metadata *extract_id3v2(char *data) {
    Metadata *metadata = malloc(sizeof(Metadata));
    metadata->title = read_metadata(data, "TIT2");
    metadata->artist = read_metadata(data, "TPE1");
    metadata->album = read_metadata(data, "TALB");
    metadata->year = atoi(read_metadata(data, "TYER"));
    metadata->track_num = atoi(read_metadata(data, "TRCK"));
    return metadata;
}

// Extract metadata from an ID3v1 tag
Metadata *extract_id3v1(char *data) {
    Metadata *metadata = malloc(sizeof(Metadata));
    metadata->title = read_metadata(data, "Title");
    metadata->artist = read_metadata(data, "Artist");
    metadata->album = read_metadata(data, "Album");
    metadata->year = atoi(read_metadata(data, "Year"));
    metadata->track_num = atoi(read_metadata(data, "Track"));
    return metadata;
}

// Extract metadata from an MP3 file
Metadata *extract_metadata(char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        return NULL;
    }
    fseek(fp, -128, SEEK_END);
    char id3v2_header[10];
    fread(id3v2_header, 10, 1, fp);
    if (strncmp(id3v2_header, "ID3", 3) == 0) {
        char id3v2_size[4];
        fread(id3v2_size, 4, 1, fp);
        int size = id3v2_size[0] << 24 | id3v2_size[1] << 16 | id3v2_size[2] << 8 | id3v2_size[3];
        char *data = malloc(size);
        fseek(fp, -size, SEEK_END);
        fread(data, size, 1, fp);
        fclose(fp);
        return extract_id3v2(data);
    } else {
        fseek(fp, -128, SEEK_END);
        char id3v1_header[3];
        fread(id3v1_header, 3, 1, fp);
        if (strncmp(id3v1_header, "TAG", 3) == 0) {
            char id3v1_data[125];
            fread(id3v1_data, 125, 1, fp);
            fclose(fp);
            return extract_id3v1(id3v1_data);
        } else {
            fclose(fp);
            return NULL;
        }
    }
}

// Print metadata
void print_metadata(Metadata *metadata) {
    printf("Title: %s\n", metadata->title);
    printf("Artist: %s\n", metadata->artist);
    printf("Album: %s\n", metadata->album);
    printf("Year: %d\n", metadata->year);
    printf("Track number: %d\n", metadata->track_num);
}

// Main function
int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    Metadata *metadata = extract_metadata(argv[1]);
    if (metadata == NULL) {
        printf("No metadata found in file.\n");
        return 1;
    }
    print_metadata(metadata);
    free(metadata->title);
    free(metadata->artist);
    free(metadata->album);
    free(metadata);
    return 0;
}