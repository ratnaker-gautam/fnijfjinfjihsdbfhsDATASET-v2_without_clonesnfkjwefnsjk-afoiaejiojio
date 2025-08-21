//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A Metadata structure to hold our metadata
typedef struct Metadata {
    char *key;
    char *value;
} Metadata;

// A linked list of Metadata elements
typedef struct MetadataList {
    Metadata *metadata;
    struct MetadataList *next;
} MetadataList;

// A function to create a new Metadata element
Metadata *newMetadata(char *key, char *value) {
    Metadata *metadata = malloc(sizeof(Metadata));
    metadata->key = strdup(key);
    metadata->value = strdup(value);
    return metadata;
}

// A function to create a new MetadataList element
MetadataList *newMetadataList(Metadata *metadata) {
    MetadataList *metadataList = malloc(sizeof(MetadataList));
    metadataList->metadata = metadata;
    metadataList->next = NULL;
    return metadataList;
}

// A function to add a new Metadata element to the end of a MetadataList
void addMetadataToList(MetadataList *metadataList, Metadata *metadata) {
    while (metadataList->next != NULL) {
        metadataList = metadataList->next;
    }
    metadataList->next = newMetadataList(metadata);
}

// A function to print a MetadataList
void printMetadataList(MetadataList *metadataList) {
    while (metadataList != NULL) {
        printf("%s: %s\n", metadataList->metadata->key, metadataList->metadata->value);
        metadataList = metadataList->next;
    }
}

// A function to free a MetadataList
void freeMetadataList(MetadataList *metadataList) {
    while (metadataList != NULL) {
        MetadataList *next = metadataList->next;
        free(metadataList->metadata->key);
        free(metadataList->metadata->value);
        free(metadataList->metadata);
        free(metadataList);
        metadataList = next;
    }
}

// A function to extract metadata from a string
MetadataList *extractMetadata(char *string) {
    MetadataList *metadataList = NULL;
    char *key = NULL;
    char *value = NULL;
    int inKey = 1;
    int inValue = 0;
    int inQuotes = 0;
    for (int i = 0; i < strlen(string); i++) {
        char c = string[i];
        if (inKey) {
            if (c == '=') {
                inKey = 0;
                inValue = 1;
            } else {
                key = realloc(key, strlen(key) + 2);
                key[strlen(key)] = c;
                key[strlen(key) + 1] = '\0';
            }
        } else if (inValue) {
            if (c == '"' && inQuotes == 0) {
                inQuotes = 1;
            } else if (c == '"' && inQuotes == 1) {
                inQuotes = 0;
            } else if (c == ',' && inQuotes == 0) {
                inValue = 0;
                inKey = 1;
                Metadata *metadata = newMetadata(key, value);
                addMetadataToList(metadataList, metadata);
                free(key);
                free(value);
                key = NULL;
                value = NULL;
            } else {
                value = realloc(value, strlen(value) + 2);
                value[strlen(value)] = c;
                value[strlen(value) + 1] = '\0';
            }
        }
    }
    if (key != NULL && value != NULL) {
        Metadata *metadata = newMetadata(key, value);
        addMetadataToList(metadataList, metadata);
        free(key);
        free(value);
    }
    return metadataList;
}

int main() {
    // A string containing some metadata
    char *string = "key1=value1, key2=\"value2\", key3='value3'";

    // Extract the metadata from the string
    MetadataList *metadataList = extractMetadata(string);

    // Print the metadata
    printMetadataList(metadataList);

    // Free the metadata
    freeMetadataList(metadataList);

    return 0;
}