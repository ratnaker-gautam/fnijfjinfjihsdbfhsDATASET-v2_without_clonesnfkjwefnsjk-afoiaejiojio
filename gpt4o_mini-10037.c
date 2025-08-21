//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_LENGTH 256
#define MAX_FILES 100

typedef struct {
    char fileName[MAX_METADATA_LENGTH];
    char author[MAX_METADATA_LENGTH];
    char dateCreated[MAX_METADATA_LENGTH];
    char description[MAX_METADATA_LENGTH];
} MetaData;

void initializeMetaData(MetaData *data, const char *fileName) {
    strncpy(data->fileName, fileName, MAX_METADATA_LENGTH);
    data->author[0] = '\0';
    data->dateCreated[0] = '\0';
    data->description[0] = '\0';
}

void displayMetaData(const MetaData *data) {
    printf("File Name: %s\n", data->fileName);
    printf("Author: %s\n", data->author[0] ? data->author : "N/A");
    printf("Date Created: %s\n", data->dateCreated[0] ? data->dateCreated : "N/A");
    printf("Description: %s\n", data->description[0] ? data->description : "N/A");
}

void setAuthor(MetaData *data, const char *author) {
    strncpy(data->author, author, MAX_METADATA_LENGTH);
}

void setDateCreated(MetaData *data, const char *date) {
    strncpy(data->dateCreated, date, MAX_METADATA_LENGTH);
}

void setDescription(MetaData *data, const char *description) {
    strncpy(data->description, description, MAX_METADATA_LENGTH);
}

void processFile(const char *fileName, MetaData *metaDataArray, int *count) {
    // Simulate metadata extraction
    initializeMetaData(&metaDataArray[*count], fileName);

    setAuthor(&metaDataArray[*count], "John Doe");
    setDateCreated(&metaDataArray[*count], "2023-09-28");
    setDescription(&metaDataArray[*count], "A sample file for C metadata extraction.");

    (*count)++;
}

void displayAllMetaData(const MetaData *metaDataArray, int count) {
    for (int i = 0; i < count; ++i) {
        printf("\nMetadata for file %d:\n", i + 1);
        displayMetaData(&metaDataArray[i]);
    }
}

int main() {
    MetaData metaDataArray[MAX_FILES];
    int fileCount = 0;

    char *files[] = {
        "example1.txt",
        "example2.txt",
        "example3.txt"
    };

    for (int i = 0; i < sizeof(files)/sizeof(files[0]); ++i) {
        processFile(files[i], metaDataArray, &fileCount);
    }

    displayAllMetaData(metaDataArray, fileCount);

    return 0;
}