//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: artistic
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_SIZE 1024

struct metadata_info {
    char *name;
    char *value;
};

struct metadata_info *metadata_info_create(const char *name, const char *value) {
    struct metadata_info *info = malloc(sizeof(*info));
    if (!info) {
        return NULL;
    }

    info->name = strdup(name);
    if (!info->name) {
        free(info);
        return NULL;
    }

    info->value = strdup(value);
    if (!info->value) {
        free(info->name);
        free(info);
        return NULL;
    }

    return info;
}

void metadata_info_destroy(struct metadata_info *info) {
    free(info->name);
    free(info->value);
    free(info);
}

int main(int argc, char **argv) {
    int opt;
    char *file_name = NULL;
    char *metadata_name = NULL;
    char *metadata_value = NULL;
    struct metadata_info *info = NULL;

    while ((opt = getopt(argc, argv, "f:n:v:")) != -1) {
        switch (opt) {
            case 'f':
                file_name = optarg;
                break;
            case 'n':
                metadata_name = optarg;
                break;
            case 'v':
                metadata_value = optarg;
                break;
            default:
                fprintf(stderr, "Usage: %s -f <file> -n <name> -v <value>\n", argv[0]);
                return EXIT_FAILURE;
        }
    }

    if (!file_name || !metadata_name || !metadata_value) {
        fprintf(stderr, "Usage: %s -f <file> -n <name> -v <value>\n", argv[0]);
        return EXIT_FAILURE;
    }

    info = metadata_info_create(metadata_name, metadata_value);
    if (!info) {
        fprintf(stderr, "Failed to create metadata info\n");
        return EXIT_FAILURE;
    }

    FILE *file = fopen(file_name, "rb");
    if (!file) {
        fprintf(stderr, "Failed to open file: %s\n", file_name);
        metadata_info_destroy(info);
        return EXIT_FAILURE;
    }

    // Read the first 1024 bytes of the file
    char buf[MAX_METADATA_SIZE];
    size_t bytes_read = fread(buf, 1, MAX_METADATA_SIZE, file);
    if (bytes_read < 0) {
        fprintf(stderr, "Failed to read from file: %s\n", file_name);
        metadata_info_destroy(info);
        fclose(file);
        return EXIT_FAILURE;
    }

    // Search for the metadata name and value
    char *found_name = NULL;
    char *found_value = NULL;
    char *ptr = buf;
    while ((ptr = strstr(ptr, info->name)) != NULL) {
        if (ptr[strlen(info->name)] == ':') {
            found_name = ptr;
            found_value = ptr + strlen(info->name) + 1;
            break;
        }
        ptr++;
    }

    if (!found_name || !found_value) {
        fprintf(stderr, "Metadata not found: %s=%s\n", info->name, info->value);
        metadata_info_destroy(info);
        fclose(file);
        return EXIT_FAILURE;
    }

    // Print the found metadata
    printf("Metadata found: %s=%s\n", found_name, found_value);

    metadata_info_destroy(info);
    fclose(file);

    return EXIT_SUCCESS;
}