//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 100

typedef struct {
    char artist[50];
    char artwork[50];
} ArtEntry;

void printArtEntries(ArtEntry* entries, int count) {
    printf("\nArt Gallery:\n");
    printf("----------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("Artist: %s\n", entries[i].artist);
        printf("Artwork: %s\n", entries[i].artwork);
        printf("----------------------------\n");
    }
}

int readCSV(const char* filename, ArtEntry* entries) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    int count = 0;
    
    // Artistic Frame: Reading the CSV header & Ignoring its presence
    fgets(line, sizeof(line), file); // Skip header line
    
    // The canvas begins: painting each line onto our array of entries
    while (fgets(line, sizeof(line), file)) {
        char* token = strtok(line, ",");
        if (token != NULL) {
            strncpy(entries[count].artist, token, sizeof(entries[count].artist));
            token = strtok(NULL, ",");
            if (token != NULL) {
                strncpy(entries[count].artwork, token, sizeof(entries[count].artwork));
            }
            count++;
        }
    }

    fclose(file);
    return count; // The masterpiece is complete, returning the count of entries
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <csv-file>\n", argv[0]);
        return 1; // Exit with a note on the misstep
    }

    ArtEntry entries[MAX_COLUMNS];
    int count = readCSV(argv[1], entries);
    
    if (count < 0) {
        return 1; // Exit gracefully if reading brought despair
    }

    printArtEntries(entries, count);
    
    return 0; // The curtain falls, but art remains
}