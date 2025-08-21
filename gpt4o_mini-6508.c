//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void extract_mp3_metadata(const char *filepath);
void extract_mp4_metadata(const char *filepath);
void print_error_and_exit(const char *message);

int main() {
    char filepath[256];
    while (1) {
        printf("Enter the file path of an MP3 or MP4 file (or 'exit' to quit): ");
        if (fgets(filepath, sizeof(filepath), stdin) == NULL) {
            print_error_and_exit("Failed to read input.");
        }

        // Remove the newline character from the string
        strtok(filepath, "\n");

        if (strcmp(filepath, "exit") == 0) {
            break;
        }

        FILE *file = fopen(filepath, "rb");
        if (!file) {
            print_error_and_exit("Error opening file. Please check the path and try again.");
        }

        // Check file type and call the respective metadata extraction function
        if (strstr(filepath, ".mp3") != NULL) {
            extract_mp3_metadata(filepath);
        } else if (strstr(filepath, ".mp4") != NULL) {
            extract_mp4_metadata(filepath);
        } else {
            printf("Unsupported file format. Please provide an MP3 or MP4 file.\n");
        }

        fclose(file);
    }

    return 0;
}

void extract_mp3_metadata(const char *filepath) {
    printf("Extracting MP3 metadata from: %s\n", filepath);
    FILE *file = fopen(filepath, "rb");
    if (!file) {
        print_error_and_exit("Could not reopen the file for reading metadata.");
    }

    // Move to the ID3v1 metadata section, typically at the end of the file
    fseek(file, -128, SEEK_END);

    char id3[128];
    fread(id3, sizeof(char), 128, file);
    
    if (strncmp(id3, "TAG", 3) == 0) {
        // Print metadata
        char title[30], artist[30], album[30], year[4], comment[30];
        strncpy(title, id3 + 3, 30);
        strncpy(artist, id3 + 33, 30);
        strncpy(album, id3 + 63, 30);
        strncpy(year, id3 + 93, 4);
        strncpy(comment, id3 + 97, 30);

        printf("Title: %s\n", title);
        printf("Artist: %s\n", artist);
        printf("Album: %s\n", album);
        printf("Year: %s\n", year);
        printf("Comment: %s\n", comment);
    } else {
        printf("No ID3v1 metadata found.\n");
    }

    fclose(file);
}

void extract_mp4_metadata(const char *filepath) {
    printf("Extracting MP4 metadata from: %s\n", filepath);
    FILE *file = fopen(filepath, "rb");
    if (!file) {
        print_error_and_exit("Could not reopen the file for reading metadata.");
    }

    // Simple read looking for the 'moov' box in a real implementation
    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    rewind(file);

    char *buffer = (char *)malloc(length);
    if (buffer == NULL) {
        print_error_and_exit("Memory allocation failed.");
    }

    fread(buffer, 1, length, file);

    // Begin searching for 'moov'
    if (memmem(buffer, length, "moov", 4) != NULL) {
        printf("Found 'moov' box, metadata extraction process begins...\n");
        // This implementation is simplified, in reality you'd process the box's structure here.
        printf("Metadata processing not fully implemented yet!\n");
    } else {
        printf("No 'moov' box found in the MP4 file.\n");
    }

    free(buffer);
    fclose(file);
}

void print_error_and_exit(const char *message) {
    fprintf(stderr, "%s\n", message);
    exit(EXIT_FAILURE);
}