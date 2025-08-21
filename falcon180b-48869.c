//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_TAGS 100

typedef struct {
    char *name;
    char *value;
} Tag;

int main(int argc, char **argv) {
    FILE *input_file;
    char input_line[MAX_LINE_LENGTH];
    char *metadata_start = "<!--";
    char *metadata_end = "-->";
    int num_tags = 0;
    Tag tags[MAX_NUM_TAGS];

    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        exit(1);
    }

    input_file = fopen(argv[1], "r");

    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(input_line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *line_start = input_line;
        char *metadata_pos = strstr(input_line, metadata_start);

        if (metadata_pos!= NULL) {
            metadata_pos += strlen(metadata_start);

            while (isspace(*metadata_pos)) {
                metadata_pos++;
            }

            char *tag_start = metadata_pos;
            char *tag_value_start = strstr(metadata_pos, "=");

            if (tag_value_start == NULL) {
                printf("Error: Invalid metadata format.\n");
                exit(1);
            }

            int tag_name_length = tag_value_start - tag_start;
            int tag_value_length = strlen(tag_value_start) - strlen(tag_start) - 1;

            if (num_tags >= MAX_NUM_TAGS) {
                printf("Error: Too many tags.\n");
                exit(1);
            }

            tags[num_tags].name = malloc(tag_name_length + 1);
            tags[num_tags].value = malloc(tag_value_length + 1);

            strncpy(tags[num_tags].name, tag_start, tag_name_length);
            strncpy(tags[num_tags].value, tag_value_start + 1, tag_value_length);

            num_tags++;
        }
    }

    fclose(input_file);

    printf("Number of tags: %d\n", num_tags);

    for (int i = 0; i < num_tags; i++) {
        printf("Tag name: %s\n", tags[i].name);
        printf("Tag value: %s\n", tags[i].value);
        printf("\n");
    }

    return 0;
}