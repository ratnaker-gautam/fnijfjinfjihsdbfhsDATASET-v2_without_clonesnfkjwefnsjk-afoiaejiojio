//Falcon2-11B DATASET v1.0 Category: Metadata Extractor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to extract metadata from a file
int extractMetadata(const char* filePath, char* metadata[]) {
    FILE* file = fopen(filePath, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    int metadataCount = 0;
    char line[256];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strstr(line, "Metadata:")!= NULL) {
            metadataCount++;
        }
    }

    metadataCount += 1; // Add 1 for the separator between metadata

    if (metadataCount == 0) {
        printf("No metadata found in %s\n", filePath);
        fclose(file);
        return 0;
    }

    metadata[0] = (char*)malloc(metadataCount * sizeof(char));
    if (metadata[0] == NULL) {
        printf("Error allocating memory\n");
        fclose(file);
        return -1;
    }

    memset(metadata[0], '\0', metadataCount * sizeof(char));
    strcat(metadata[0], "Metadata: ");

    for (int i = 1; i < metadataCount; i++) {
        metadata[i] = (char*)malloc(256 * sizeof(char));
        if (metadata[i] == NULL) {
            printf("Error allocating memory\n");
            fclose(file);
            return -1;
        }
        memset(metadata[i], '\0', 256 * sizeof(char));
        strcat(metadata[i], line);
    }

    strcat(metadata[metadataCount - 1], "\n");

    fclose(file);

    return metadataCount;
}

int main() {
    const char* filePath = "example.txt";
    char metadata[10];
    int metadataCount = extractMetadata(filePath, metadata);

    if (metadataCount > 0) {
        printf("Metadata found in %s:\n", filePath);
        for (int i = 0; i < metadataCount; i++) {
            printf("%s\n", metadata[i]);
        }
    } else {
        printf("No metadata found in %s\n", filePath);
    }

    return 0;
}