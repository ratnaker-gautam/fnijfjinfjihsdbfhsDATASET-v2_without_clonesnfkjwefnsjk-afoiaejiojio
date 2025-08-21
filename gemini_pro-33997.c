//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_PATH 1024

void print_usage(char *argv[]) {
    printf("Usage: %s [options] <file>\n", argv[0]);
    printf("Options:\n");
    printf("  -h, --help            Print this help message\n");
    printf("  -v, --verbose         Enable verbose output\n");
    printf("  -o, --output <file>    Save metadata to file\n");
}

void extract_metadata(char *file, char *output) {
    struct stat st;
    FILE *fp;
    char *metadata;
    int i;

    if (stat(file, &st) == -1) {
        perror("stat");
        return;
    }

    fp = fopen(output, "w");
    if (fp == NULL) {
        perror("fopen");
        return;
    }

    metadata = malloc(st.st_size);
    if (metadata == NULL) {
        perror("malloc");
        return;
    }

    if (fread(metadata, st.st_size, 1, fp) != 1) {
        perror("fread");
        return;
    }

    for (i = 0; i < st.st_size; i++) {
        printf("%02x ", metadata[i]);
    }

    printf("\n");

    free(metadata);
    fclose(fp);
}

int main(int argc, char *argv[]) {
    int opt;
    char *file = NULL;
    char *output = NULL;
    int verbose = 0;

    while ((opt = getopt(argc, argv, "hvo:")) != -1) {
        switch (opt) {
            case 'h':
                print_usage(argv);
                return 0;

            case 'v':
                verbose = 1;
                break;

            case 'o':
                output = optarg;
                break;

            default:
                print_usage(argv);
                return 1;
        }
    }

    if (optind >= argc) {
        print_usage(argv);
        return 1;
    }

    file = argv[optind];

    if (output == NULL) {
        output = "metadata.txt";
    }

    extract_metadata(file, output);

    return 0;
}