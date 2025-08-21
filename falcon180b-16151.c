//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct metadata_tag {
    char name[64];
    char value[MAX_LINE_LENGTH];
} metadata_tag_t;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <image_file>\n", argv[0]);
        return 1;
    }

    FILE* fp = fopen(argv[1], "rb");
    if (!fp) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    metadata_tag_t tags[100];
    int tag_count = 0;

    char buffer[MAX_LINE_LENGTH];
    while (fgets(buffer, MAX_LINE_LENGTH, fp)) {
        char* line = strdup(buffer);
        char* token = strtok(line, ":");
        if (!token) {
            free(line);
            continue;
        }

        strncpy(tags[tag_count].name, token, 64);
        token = strtok(NULL, ":");
        if (!token) {
            free(line);
            continue;
        }

        strncpy(tags[tag_count].value, token, MAX_LINE_LENGTH);
        tag_count++;

        free(line);
    }

    fclose(fp);

    printf("Image Metadata:\n");
    printf("-----------------\n");
    for (int i = 0; i < tag_count; i++) {
        printf("%s: %s\n", tags[i].name, tags[i].value);
    }

    return 0;
}