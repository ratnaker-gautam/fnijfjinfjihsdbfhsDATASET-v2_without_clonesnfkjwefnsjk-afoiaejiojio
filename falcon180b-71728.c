//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024
#define MAX_NUM_TAGS 100

typedef struct {
    char *name;
    char *value;
} tag_t;

int num_tags = 0;
tag_t tags[MAX_NUM_TAGS];

void add_tag(char *name, char *value) {
    if (num_tags >= MAX_NUM_TAGS) {
        printf("Error: Max number of tags reached.\n");
        exit(1);
    }

    tags[num_tags].name = strdup(name);
    tags[num_tags].value = strdup(value);

    num_tags++;
}

void print_tags() {
    printf("Tags:\n");
    for (int i = 0; i < num_tags; i++) {
        printf("Name: %s\nValue: %s\n", tags[i].name, tags[i].value);
    }
}

int main() {
    char line[MAX_LINE_LEN];
    char *pos;
    char *name, *value;

    printf("Cyberpunk C Metadata Extractor\n");

    while (fgets(line, MAX_LINE_LEN, stdin)!= NULL) {
        pos = strchr(line, ':');

        if (pos == NULL) {
            printf("Invalid line format.\n");
            continue;
        }

        *pos = '\0';

        name = line;
        value = pos + 1;

        add_tag(name, value);
    }

    print_tags();

    return 0;
}