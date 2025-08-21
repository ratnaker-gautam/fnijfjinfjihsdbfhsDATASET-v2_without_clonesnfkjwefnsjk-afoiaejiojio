//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA 256
#define MAX_ARTIST_LENGTH 100
#define MAX_TITLE_LENGTH 100
#define MAX_GENRE_LENGTH 100

typedef struct {
    char artist[MAX_ARTIST_LENGTH];
    char title[MAX_TITLE_LENGTH];
    char genre[MAX_GENRE_LENGTH];
    int year;
} SongMetadata;

void extractMetadata(const char *line, SongMetadata *metadata) {
    char *token;
    char *rest = strdup(line);
    
    // Logically splitting based on comma delimiter
    token = strtok(rest, ",");
    if (token) {
        strncpy(metadata->artist, token, MAX_ARTIST_LENGTH - 1);
        metadata->artist[MAX_ARTIST_LENGTH - 1] = '\0'; // Ensure null termination
    }

    token = strtok(NULL, ",");
    if (token) {
        strncpy(metadata->title, token, MAX_TITLE_LENGTH - 1);
        metadata->title[MAX_TITLE_LENGTH - 1] = '\0'; // Ensure null termination
    }

    token = strtok(NULL, ",");
    if (token) {
        strncpy(metadata->genre, token, MAX_GENRE_LENGTH - 1);
        metadata->genre[MAX_GENRE_LENGTH - 1] = '\0'; // Ensure null termination
    }

    token = strtok(NULL, ",");
    if (token) {
        metadata->year = atoi(token);
    }

    free(rest);
}

void displayMetadata(const SongMetadata *metadata) {
    printf("Artist: %s\n", metadata->artist);
    printf("Title: %s\n", metadata->title);
    printf("Genre: %s\n", metadata->genre);
    printf("Year: %d\n", metadata->year);
}

int main() {
    char *metadataLines[] = {
        "The Beatles,Hey Jude,Rock,1968",
        "Adele,Someone Like You,Pop,2011",
        "Queen Bohemian Rhapsody,Rock,1975",
        "Taylor Swift,Lover,Pop,2019",
        NULL // Ending with NULL for easy loop
    };

    printf("Welcome to the Curious Metadata Extractor!\n");
    printf("=========================================\n");

    for (int i = 0; metadataLines[i] != NULL; i++) {
        SongMetadata metadata = {0};
        extractMetadata(metadataLines[i], &metadata);
        printf("Extracted Metadata for Song %d:\n", i + 1);
        displayMetadata(&metadata);
        printf("-----------------------------------------\n");
    }

    printf("All metadata has been extracted with great curiosity!\n");
    return 0;
}