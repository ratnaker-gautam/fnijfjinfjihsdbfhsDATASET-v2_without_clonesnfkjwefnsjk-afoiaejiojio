//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char title[100];
    char artist[100];
    char album[100];
    int year;
    int duration; // Duration in seconds
} Metadata;

void initializeMetadata(Metadata *meta) {
    strcpy(meta->title, "Unknown Title");
    strcpy(meta->artist, "Unknown Artist");
    strcpy(meta->album, "Unknown Album");
    meta->year = 0;
    meta->duration = 0; // Default duration
}

void displayMetadata(const Metadata *meta) {
    printf("Music Metadata:\n");
    printf("Title: %s\n", meta->title);
    printf("Artist: %s\n", meta->artist);
    printf("Album: %s\n", meta->album);
    printf("Year: %d\n", meta->year);
    printf("Duration: %d seconds\n", meta->duration);
}

void parseMetadata(const char *filepath, Metadata *meta) {
    FILE *file = fopen(filepath, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Title: ") == line) {
            sscanf(line, "Title: %[^\n]", meta->title);
        } else if (strstr(line, "Artist: ") == line) {
            sscanf(line, "Artist: %[^\n]", meta->artist);
        } else if (strstr(line, "Album: ") == line) {
            sscanf(line, "Album: %[^\n]", meta->album);
        } else if (strstr(line, "Year: ") == line) {
            sscanf(line, "Year: %d", &meta->year);
        } else if (strstr(line, "Duration: ") == line) {
            sscanf(line, "Duration: %d", &meta->duration);
        }
    }

    fclose(file);
}

void saveMetadata(const char *filepath, const Metadata *meta) {
    FILE *file = fopen(filepath, "w");
    if (!file) {
        perror("Could not open file");
        return;
    }

    fprintf(file, "Title: %s\n", meta->title);
    fprintf(file, "Artist: %s\n", meta->artist);
    fprintf(file, "Album: %s\n", meta->album);
    fprintf(file, "Year: %d\n", meta->year);
    fprintf(file, "Duration: %d\n", meta->duration);

    fclose(file);
}

void updateMetadata(Metadata *meta) {
    char choice;
    printf("Do you want to update the metadata? (y/n): ");
    scanf(" %c", &choice);
    if (choice == 'y') {
        printf("Enter new Title: ");
        getchar(); // Clear newline
        fgets(meta->title, sizeof(meta->title), stdin);
        meta->title[strcspn(meta->title, "\n")] = 0; // Remove newline

        printf("Enter new Artist: ");
        fgets(meta->artist, sizeof(meta->artist), stdin);
        meta->artist[strcspn(meta->artist, "\n")] = 0;

        printf("Enter new Album: ");
        fgets(meta->album, sizeof(meta->album), stdin);
        meta->album[strcspn(meta->album, "\n")] = 0;

        printf("Enter new Year: ");
        scanf("%d", &meta->year);

        printf("Enter new Duration (in seconds): ");
        scanf("%d", &meta->duration);
    }
}

int main() {
    Metadata meta;
    initializeMetadata(&meta);

    const char *inputFile = "music_metadata.txt";
    parseMetadata(inputFile, &meta);
    displayMetadata(&meta);

    updateMetadata(&meta);
    displayMetadata(&meta);

    const char *outputFile = "updated_music_metadata.txt";
    saveMetadata(outputFile, &meta);
    printf("Updated metadata saved to %s\n", outputFile);

    return 0;
}