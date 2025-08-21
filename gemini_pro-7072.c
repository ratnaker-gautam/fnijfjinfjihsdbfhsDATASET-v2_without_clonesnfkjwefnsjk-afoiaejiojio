//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libgen.h>
#include <getopt.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <ctype.h>
#include <errno.h>

#define MAX_PATH 1024
#define MAX_VALUE 1024

// Supported metadata types
enum metadata_type {
    TYPE_UNKNOWN,
    TYPE_STRING,
    TYPE_NUMBER,
    TYPE_DATE,
    TYPE_BOOLEAN
};

// Metadata entry struct
struct metadata_entry {
    char *name;
    enum metadata_type type;
    char *value;
};

// Function to parse a metadata file
int parse_metadata_file(const char *path, struct metadata_entry **entries)
{
    int fd, ret, line_num = 0;
    char line[MAX_PATH];
    char *name, *value, *ptr;
    enum metadata_type type;

    fd = open(path, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return -1;
    }

    *entries = NULL;

    while ((ret = read(fd, line, sizeof(line))) > 0) {
        line_num++;

        // Skip empty lines
        if (line[0] == '\n' || line[0] == '\r') {
            continue;
        }

        // Parse line
        name = strtok(line, ":");
        if (name == NULL) {
            fprintf(stderr, "Invalid metadata file format: line %d\n", line_num);
            close(fd);
            return -1;
        }

        value = strtok(NULL, "\n");
        if (value == NULL) {
            fprintf(stderr, "Invalid metadata file format: line %d\n", line_num);
            close(fd);
            return -1;
        }

        // Determine metadata type
        ptr = value;
        while (*ptr != '\0') {
            if (!isdigit(*ptr) && *ptr != '.' && *ptr != '-' && *ptr != '/') {
                type = TYPE_STRING;
                break;
            }
            ptr++;
        }
        if (type == TYPE_UNKNOWN) {
            type = TYPE_NUMBER;
        }

        // Create metadata entry
        struct metadata_entry *entry = malloc(sizeof(struct metadata_entry));
        if (entry == NULL) {
            perror("malloc");
            close(fd);
            return -1;
        }
        entry->name = strdup(name);
        if (entry->name == NULL) {
            perror("strdup");
            close(fd);
            return -1;
        }
        entry->type = type;
        entry->value = strdup(value);
        if (entry->value == NULL) {
            perror("strdup");
            close(fd);
            return -1;
        }

        // Add entry to array
        *entries = realloc(*entries, (line_num + 1) * sizeof(struct metadata_entry));
        if (*entries == NULL) {
            perror("realloc");
            close(fd);
            return -1;
        }
        (*entries)[line_num - 1] = *entry;
    }

    if (ret == -1) {
        perror("read");
        close(fd);
        return -1;
    }

    close(fd);

    return line_num;
}

// Function to print metadata entries
void print_metadata_entries(struct metadata_entry *entries, int num_entries)
{
    int i;

    for (i = 0; i < num_entries; i++) {
        printf("%s: ", entries[i].name);
        switch (entries[i].type) {
            case TYPE_STRING:
                printf("%s\n", entries[i].value);
                break;
            case TYPE_NUMBER:
                printf("%ld\n", strtol(entries[i].value, NULL, 10));
                break;
            case TYPE_DATE:
                printf("%s\n", entries[i].value);
                break;
            case TYPE_BOOLEAN:
                printf("%s\n", entries[i].value);
                break;
            default:
                printf("Unknown type\n");
                break;
        }
    }
}

// Main function
int main(int argc, char **argv)
{
    const char *path;
    struct metadata_entry *entries = NULL;
    int num_entries;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <metadata file>\n", basename(argv[0]));
        return EXIT_FAILURE;
    }

    path = argv[1];

    num_entries = parse_metadata_file(path, &entries);
    if (num_entries == -1) {
        return EXIT_FAILURE;
    }

    print_metadata_entries(entries, num_entries);

    for (int i = 0; i < num_entries; i++) {
        free(entries[i].name);
        free(entries[i].value);
    }
    free(entries);

    return EXIT_SUCCESS;
}