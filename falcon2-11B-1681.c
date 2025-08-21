//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <getopt.h>

#define USAGE "usage: %s [-c] [-o output] [-a] [-f input] [-n]\n"

int main(int argc, char *argv[]) {
    int c;
    int is_append = 0;
    int is_create = 0;
    int is_overwrite = 0;
    char *input_filename = NULL;
    char *output_filename = NULL;

    while ((c = getopt(argc, argv, "o:f:n:c"))!= -1) {
        switch (c) {
            case 'o':
                output_filename = optarg;
                break;
            case 'f':
                input_filename = optarg;
                break;
            case 'n':
                is_append = 1;
                break;
            case 'c':
                is_create = 1;
                break;
            case '?':
                fprintf(stderr, USAGE, argv[0]);
                exit(EXIT_FAILURE);
        }
    }

    if (input_filename == NULL || output_filename == NULL) {
        fprintf(stderr, USAGE, argv[0]);
        exit(EXIT_FAILURE);
    }

    if (is_overwrite && is_append && is_create) {
        fprintf(stderr, "Error: You can only specify one mode of operation\n");
        exit(EXIT_FAILURE);
    }

    if (is_append && (is_create || is_overwrite)) {
        fprintf(stderr, "Error: Cannot append to an existing file\n");
        exit(EXIT_FAILURE);
    }

    if (is_create && is_overwrite) {
        fprintf(stderr, "Error: Cannot create and overwrite a file\n");
        exit(EXIT_FAILURE);
    }

    FILE *input_file = fopen(input_filename, "r");
    FILE *output_file = fopen(output_filename, "w");

    if (input_file == NULL || output_file == NULL) {
        fprintf(stderr, "Error: Unable to open file\n");
        exit(EXIT_FAILURE);
    }

    if (is_append) {
        char line[1000];
        while (fgets(line, sizeof(line), input_file)) {
            fprintf(output_file, "%s\n", line);
        }
        fclose(input_file);
    } else if (is_create) {
        fclose(input_file);
    } else if (is_overwrite) {
        fclose(output_file);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}