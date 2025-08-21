//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct metadata {
    char *title;
    char *artist;
    char *album;
    int year;
    int track;
};

struct metadata extract_metadata(char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    char line[1024];
    struct metadata metadata;
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "Title:", 6) == 0) {
            metadata.title = strdup(strtok(line + 6, "\n"));
        } else if (strncmp(line, "Artist:", 7) == 0) {
            metadata.artist = strdup(strtok(line + 7, "\n"));
        } else if (strncmp(line, "Album:", 6) == 0) {
            metadata.album = strdup(strtok(line + 6, "\n"));
        } else if (strncmp(line, "Year:", 5) == 0) {
            metadata.year = atoi(strtok(line + 5, "\n"));
        } else if (strncmp(line, "Track:", 6) == 0) {
            metadata.track = atoi(strtok(line + 6, "\n"));
        }
    }

    fclose(f);

    return metadata;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    struct metadata metadata = extract_metadata(argv[1]);

    printf("Title: %s\n", metadata.title);
    printf("Artist: %s\n", metadata.artist);
    printf("Album: %s\n", metadata.album);
    printf("Year: %d\n", metadata.year);
    printf("Track: %d\n", metadata.track);

    free(metadata.title);
    free(metadata.artist);
    free(metadata.album);

    return EXIT_SUCCESS;
}