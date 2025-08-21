//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include <sys/stat.h>
#include <time.h>

#define METADATA_MAX_LENGTH 4096

typedef struct {
    char *filename;
    char *metadata;
} file_metadata;

static void print_usage(char *progname) {
    printf("Usage: %s [-h] [-f filename] [-m metadata]\n", progname);
    printf("Options:\n");
    printf("  -h, --help             Print this help message and exit\n");
    printf("  -f, --filename         Specify the filename to extract metadata from\n");
    printf("  -m, --metadata         Specify the metadata to extract (e.g., creation_date, last_modified_date, file_size)\n");
}

static int extract_metadata(file_metadata *file, char *metadata) {
    struct stat statbuf;

    if (stat(file->filename, &statbuf) == -1) {
        perror("stat");
        return -1;
    }

    if (strcmp(metadata, "creation_date") == 0) {
        file->metadata = ctime(&statbuf.st_ctime);
    } else if (strcmp(metadata, "last_modified_date") == 0) {
        file->metadata = ctime(&statbuf.st_mtime);
    } else if (strcmp(metadata, "file_size") == 0) {
        file->metadata = malloc(METADATA_MAX_LENGTH);
        if (file->metadata == NULL) {
            perror("malloc");
            return -1;
        }
        snprintf(file->metadata, METADATA_MAX_LENGTH, "%ld", statbuf.st_size);
    } else {
        fprintf(stderr, "Invalid metadata type: %s\n", metadata);
        return -1;
    }

    return 0;
}

int main(int argc, char *argv[]) {
    int opt;
    char *filename = NULL;
    char *metadata = NULL;
    file_metadata file;

    while ((opt = getopt(argc, argv, "hf:m:")) != -1) {
        switch (opt) {
            case 'h':
                print_usage(argv[0]);
                exit(EXIT_SUCCESS);
            case 'f':
                filename = optarg;
                break;
            case 'm':
                metadata = optarg;
                break;
            default:
                fprintf(stderr, "Invalid option: %c\n", opt);
                print_usage(argv[0]);
                exit(EXIT_FAILURE);
        }
    }

    if (filename == NULL) {
        fprintf(stderr, "No filename specified\n");
        print_usage(argv[0]);
        exit(EXIT_FAILURE);
    }

    if (metadata == NULL) {
        fprintf(stderr, "No metadata specified\n");
        print_usage(argv[0]);
        exit(EXIT_FAILURE);
    }

    file.filename = filename;
    file.metadata = NULL;

    if (extract_metadata(&file, metadata) == -1) {
        exit(EXIT_FAILURE);
    }

    printf("%s: %s", file.filename, file.metadata);

    free(file.metadata);

    return EXIT_SUCCESS;
}