//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 256
#define MAX_METADATA_LEN 1024

char metadata_start[] = "__RCSID__";
char metadata_end[] = "\n";

int extract_metadata(char *buffer, char **metadata) {
    char *start = NULL;
    char *end = NULL;
    char *temp = NULL;

    start = strstr(buffer, metadata_start);
    if (start == NULL) {
        *metadata = NULL;
        return 0;
    }

    size_t len = strlen(metadata_start);
    end = start + len;

    temp = (char *)malloc((size_t)(end - start + 1));
    if (temp == NULL) {
        return 1;
    }

    strncpy(temp, start, end - start);
    temp[end - start] = '\0';

    *metadata = temp;
    return 1;
}

char *get_metadata(const char *path) {
    FILE *file = NULL;
    char buffer[MAX_LINE_LEN] = {0};
    char *metadata = NULL;
    int ret = 0;

    file = fopen(path, "r");
    if (file == NULL) {
        return NULL;
    }

    while (fgets(buffer, MAX_LINE_LEN, file) != NULL) {
        ret = extract_metadata(buffer, &metadata);
        if (ret) {
            break;
        }
    }

    fclose(file);
    return metadata;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <path_to_c_file>\n", argv[0]);
        return 1;
    }

    char *metadata = get_metadata(argv[1]);
    if (metadata == NULL) {
        printf("Failed to extract metadata from file: %s\n", argv[1]);
        return 1;
    }

    printf("Metadata for file '%s': %s\n", argv[1], metadata);
    free(metadata);

    return 0;
}