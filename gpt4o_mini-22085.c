//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAGS 100
#define MAX_TAG_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char tag[MAX_TAG_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

typedef struct {
    Metadata tags[MAX_TAGS];
    int count;
} MetadataList;

void initializeMetadataList(MetadataList *metaList) {
    metaList->count = 0;
}

void addTag(MetadataList *metaList, const char *tag, const char *value) {
    if (metaList->count < MAX_TAGS) {
        strncpy(metaList->tags[metaList->count].tag, tag, MAX_TAG_LENGTH - 1);
        strncpy(metaList->tags[metaList->count].value, value, MAX_VALUE_LENGTH - 1);
        metaList->count++;
    } else {
        printf("Maximum tag limit reached.\n");
    }
}

void displayMetadata(const MetadataList *metaList) {
    printf("Metadata Entries:\n");
    for (int i = 0; i < metaList->count; i++) {
        printf("Tag: %s, Value: %s\n", metaList->tags[i].tag, metaList->tags[i].value);
    }
}

void searchMetadata(const MetadataList *metaList, const char *tag) {
    for (int i = 0; i < metaList->count; i++) {
        if (strcmp(metaList->tags[i].tag, tag) == 0) {
            printf("Found - Tag: %s, Value: %s\n", metaList->tags[i].tag, metaList->tags[i].value);
            return;
        }
    }
    printf("Tag '%s' not found.\n", tag);
}

void removeTag(MetadataList *metaList, const char *tag) {
    int found = -1;

    for (int i = 0; i < metaList->count; i++) {
        if (strcmp(metaList->tags[i].tag, tag) == 0) {
            found = i;
            break;
        }
    }

    if (found != -1) {
        for (int i = found; i < metaList->count - 1; i++) {
            metaList->tags[i] = metaList->tags[i + 1];
        }
        metaList->count--;
        printf("Tag '%s' removed successfully.\n", tag);
    } else {
        printf("Tag '%s' not found for removal.\n", tag);
    }
}

void saveMetadataToFile(const MetadataList *metaList, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Unable to open file for writing.\n");
        return;
    }
    for (int i = 0; i < metaList->count; i++) {
        fprintf(file, "%s:%s\n", metaList->tags[i].tag, metaList->tags[i].value);
    }
    fclose(file);
    printf("Metadata saved to '%s'\n", filename);
}

void loadMetadataFromFile(MetadataList *metaList, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Unable to open file for reading.\n");
        return;
    }

    char line[160];
    while (fgets(line, sizeof(line), file)) {
        char tag[MAX_TAG_LENGTH];
        char value[MAX_VALUE_LENGTH];
        if (sscanf(line, "%49[^:]:%99[^\n]", tag, value) == 2) {
            addTag(metaList, tag, value);
        }
    }
    fclose(file);
    printf("Metadata loaded from '%s'\n", filename);
}

int main() {
    MetadataList myMetadata;
    initializeMetadataList(&myMetadata);

    addTag(&myMetadata, "Author", "John Doe");
    addTag(&myMetadata, "Title", "Calm Programming in C");
    addTag(&myMetadata, "Year", "2023");

    displayMetadata(&myMetadata);

    searchMetadata(&myMetadata, "Title");

    removeTag(&myMetadata, "Author");

    displayMetadata(&myMetadata);

    saveMetadataToFile(&myMetadata, "metadata.txt");
    initializeMetadataList(&myMetadata);
    loadMetadataFromFile(&myMetadata, "metadata.txt");

    displayMetadata(&myMetadata);

    return 0;
}