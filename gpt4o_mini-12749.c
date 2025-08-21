//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char title[100];
    char artist[100];
    char album[100];
    int year;
    char genre[50];
} MetaData;

void print_metadata(MetaData meta) {
    printf("O! What light through yonder window breaks?\n");
    printf("Title: %s\n", meta.title);
    printf("Artist: %s\n", meta.artist);
    printf("Album: %s\n", meta.album);
    printf("Year of Release: %d\n", meta.year);
    printf("Genre: %s\n", meta.genre);
}

void extract_metadata(const char *filename, MetaData *meta) {
    FILE *file = fopen(filename, "r");
    
    if (!file) {
        fprintf(stderr, "Alas! The file doth not exist.\n");
        exit(EXIT_FAILURE);
    }

    // Sample metadata extraction logic (For demonstration, data is hard-coded)
    strcpy(meta->title, "A Midsummer Night's Dream");
    strcpy(meta->artist, "William Shakespeare");
    strcpy(meta->album, "Theatrical Works");
    meta->year = 1595;
    strcpy(meta->genre, "Tragedy");

    fclose(file);
}

void create_file(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Alas! Unable to create the file.\n");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "This file holds the tales of star-crossed lovers.\n");
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    MetaData meta;

    // Create a sample file for extraction to mimic real conditions.
    create_file(filename);

    // Extracting metadata
    extract_metadata(filename, &meta);
    
    // Printing the romantic metadata
    print_metadata(meta);
    
    printf("The course of true love never did run smooth.\n");
    return EXIT_SUCCESS;
}