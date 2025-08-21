//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include <getopt.h>

#define METADATA_SIZE 1024

int main(int argc, char *argv[])
{
    FILE *file;
    char *filename;
    char *metadata;
    int c;

    /* Parse command-line options */
    while ((c = getopt(argc, argv, "f:")) != -1) {
        switch (c) {
        case 'f':
            filename = optarg;
            break;
        default:
            fprintf(stderr, "Usage: %s [-f filename]\n", argv[0]);
            return EXIT_FAILURE;
        }
    }

    if (filename == NULL) {
        fprintf(stderr, "Error: no filename specified\n");
        return EXIT_FAILURE;
    }

    /* Open the file */
    file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return EXIT_FAILURE;
    }

    /* Allocate memory for the metadata */
    metadata = malloc(METADATA_SIZE);
    if (metadata == NULL) {
        fprintf(stderr, "Error: could not allocate memory for metadata\n");
        return EXIT_FAILURE;
    }

    /* Read the metadata from the file */
    while (fgets(metadata, METADATA_SIZE, file) != NULL) {
        /* Remove any newline characters from the metadata */
        metadata[strcspn(metadata, "\n")] = '\0';

        /* Print the metadata to the console */
        printf("%s\n", metadata);
    }

    /* Free the memory allocated for the metadata */
    free(metadata);

    /* Close the file */
    fclose(file);

    return EXIT_SUCCESS;
}