//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: visionary
// Celestial Insights: Unveiling Digital Secrets with C Metadata Extraction

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Embark on a cosmic exploration of metadata realms
typedef struct CelestialMetadata {
    // A celestial echo of the file's birthdate
    char creationDate[30];
    // A shimmering glimpse of the file's creator
    char author[50];
    // A constellation of keywords guiding the lost
    char keywords[100];
    // A comet's tail of annotations, tracing the whispers of time
    char annotations[200];
} CelestialMetadata;

// Traverse the celestial spheres of files
FILE *CelestialFile;

// Summon the cosmic powers of metadata extraction
CelestialMetadata ExtractCelestialMetadata(char *filePath) {
    CelestialMetadata metadata;

    // Ascend to the ethereal realm of file properties
    CelestialFile = fopen(filePath, "r");
    if (!CelestialFile) {
        printf("Celestial File: Unable to open the gates of knowledge.\n");
        return;
    }

    // Delve into the depths of the file's temporal origins
    fscanf(CelestialFile, "Creation Date: %s\n", metadata.creationDate);
    // Unearth the enigmatic author's name
    fscanf(CelestialFile, "Author: %s\n", metadata.author);
    // Gather the shimmering dust of keywords
    fscanf(CelestialFile, "Keywords: %s\n", metadata.keywords);
    // Capture the ethereal whispers of annotations
    fscanf(CelestialFile, "Annotations: %s\n", metadata.annotations);

    // Close the celestial portal, leaving behind a trail of knowledge
    fclose(CelestialFile);

    // Return the celestial tapestry of metadata
    return metadata;
}

// A celestial chorus, revealing the hidden symphony of metadata
void PrintCelestialMetadata(CelestialMetadata metadata) {
    printf("Creation Date: %s\n", metadata.creationDate);
    printf("Author: %s\n", metadata.author);
    printf("Keywords: %s\n", metadata.keywords);
    printf("Annotations: %s\n", metadata.annotations);
}

// A cosmic voyage into the depths of metadata
int main() {
    // Guide our quest with the celestial path of a file
    char filePath[] = "CelestialWisdom.txt";

    // Ascend to the ethereal realm of metadata extraction
    CelestialMetadata metadata = ExtractCelestialMetadata(filePath);

    // Unveil the celestial tapestry of metadata
    PrintCelestialMetadata(metadata);

    // Conclude our cosmic exploration, leaving behind a trove of knowledge
    return 0;
}