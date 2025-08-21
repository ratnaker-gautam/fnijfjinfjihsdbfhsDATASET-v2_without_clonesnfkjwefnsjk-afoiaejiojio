//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_TAGS 10

typedef struct {
    char *key;
    char *value;
} Tag;

int main(int argc, char **argv) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    char *metadata_start = "<!DOCTYPE html>";
    char *metadata_end = "</head>";
    int num_tags = 0;
    Tag tags[MAX_NUM_TAGS];

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        if (strstr(line, metadata_start)!= NULL) {
            char *tag_start = strstr(line, "<meta");
            while (tag_start!= NULL) {
                char *tag_end = strstr(tag_start, ">");
                if (tag_end!= NULL) {
                    *tag_end = '\0';
                    char *key = tag_start + 6;
                    char *value_start = strstr(tag_start, "content=");
                    if (value_start!= NULL) {
                        char *value_end = strstr(value_start, "\"");
                        if (value_end!= NULL) {
                            *value_end = '\0';
                            char *value = value_start + 9;
                            if (num_tags < MAX_NUM_TAGS) {
                                tags[num_tags].key = strdup(key);
                                tags[num_tags].value = strdup(value);
                                num_tags++;
                            }
                        }
                    }
                }
                tag_start = strstr(tag_start + 1, "<meta");
            }
        } else if (strstr(line, metadata_end)!= NULL) {
            break;
        }
    }

    fclose(input_file);

    if (num_tags == 0) {
        fprintf(stdout, "No metadata found.\n");
    } else {
        fprintf(stdout, "Metadata:\n");
        for (int i = 0; i < num_tags; i++) {
            fprintf(stdout, "%s: %s\n", tags[i].key, tags[i].value);
        }
    }

    return 0;
}