//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

struct metadata {
    char title[100];
    char artist[100];
    char album[100];
    char year[10];
    char genre[100];
};

int main() {
    struct metadata metadata;
    char buffer[MAX_BUFFER_SIZE];
    char *token;
    char *delimiter = " - ";
    int i = 0;

    // Open the file
    FILE *fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Read the file line by line
    while (fgets(buffer, MAX_BUFFER_SIZE, fp) != NULL) {
        // Tokenize the line
        token = strtok(buffer, delimiter);
        if (token != NULL) {
            // Extract the metadata
            strcpy(metadata.title, token);
            token = strtok(NULL, delimiter);
            if (token != NULL) {
                strcpy(metadata.artist, token);
                token = strtok(NULL, delimiter);
                if (token != NULL) {
                    strcpy(metadata.album, token);
                    token = strtok(NULL, delimiter);
                    if (token != NULL) {
                        strcpy(metadata.year, token);
                        token = strtok(NULL, delimiter);
                        if (token != NULL) {
                            strcpy(metadata.genre, token);
                        }
                    }
                }
            }
        }
    }

    // Print the metadata
    printf("Title: %s\n", metadata.title);
    printf("Artist: %s\n", metadata.artist);
    printf("Album: %s\n", metadata.album);
    printf("Year: %s\n", metadata.year);
    printf("Genre: %s\n", metadata.genre);

    // Close the file
    fclose(fp);

    return 0;
}