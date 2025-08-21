//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_LENGTH 1024

typedef struct {
    char name[64];
    char type[16];
    int line_number;
} Metadata;

void extract_metadata(char *file_path, Metadata *metadata, int *num_metadata) {
    FILE *file = fopen(file_path, "r");
    char line[MAX_METADATA_LENGTH];
    int num_lines = 0;

    if (file == NULL) {
        printf("Error: Unable to open file %s\n", file_path);
        *num_metadata = 0;
        return;
    }

    while (fgets(line, MAX_METADATA_LENGTH, file) != NULL) {
        num_lines++;

        if (strstr(line, "/*") && strstr(line, "*/")) {
            int start_pos = strlen(line) - strlen(line + strlen(line) - 1);
            int end_pos = start_pos - strlen("/*");
            char metadata_line[MAX_METADATA_LENGTH];
            strncpy(metadata_line, line + start_pos, end_pos - start_pos);
            metadata_line[end_pos - start_pos] = '\0';

            sscanf(metadata_line, "/* %s %d */", metadata[*num_metadata].name, &metadata[*num_metadata].line_number);
            (*num_metadata)++;
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Metadata metadata[128];
    int num_metadata = 0;

    extract_metadata(argv[1], metadata, &num_metadata);

    printf("Extracted Metadata:\n");
    for (int i = 0; i < num_metadata; i++) {
        printf("Name: %s, Type: N/A, Line Number: %d\n", metadata[i].name, metadata[i].line_number);
    }

    return 0;
}