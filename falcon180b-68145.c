//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_NUM_TAGS 10

typedef struct {
    char name[MAX_LINE_LENGTH];
    char value[MAX_LINE_LENGTH];
} tag_t;

int num_tags = 0;
tag_t tags[MAX_NUM_TAGS];

void add_tag(const char* name, const char* value) {
    if (num_tags >= MAX_NUM_TAGS) {
        printf("Error: Maximum number of tags reached.\n");
        exit(1);
    }

    strncpy(tags[num_tags].name, name, MAX_LINE_LENGTH);
    strncpy(tags[num_tags].value, value, MAX_LINE_LENGTH);

    num_tags++;
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(1);
    }

    FILE* input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    FILE* output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char* token = strtok(line, ":");
        while (token!= NULL) {
            char* name = strtok(token, "=");
            char* value = strtok(NULL, "=");

            if (name == NULL || value == NULL) {
                printf("Error: Invalid tag format.\n");
                fclose(input_file);
                fclose(output_file);
                exit(1);
            }

            add_tag(name, value);

            token = strtok(NULL, ":");
        }
    }

    fclose(input_file);
    fclose(output_file);

    printf("Metadata extraction complete.\n");

    return 0;
}