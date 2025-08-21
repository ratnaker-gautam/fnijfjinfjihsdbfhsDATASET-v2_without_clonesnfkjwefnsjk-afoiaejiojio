//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_NUM_TAGS 100

typedef struct {
    char *name;
    char *value;
} Tag;

int num_tags = 0;
Tag tags[MAX_NUM_TAGS];

void add_tag(char *name, char *value) {
    if (num_tags >= MAX_NUM_TAGS) {
        printf("Error: Too many tags. Maximum is %d.\n", MAX_NUM_TAGS);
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
    char *name, *value;
    while (fgets(line, MAX_LINE_LEN, stdin)!= NULL) {
        if (line[0] == '<') {
            name = strtok(line, " ");
            value = strtok(NULL, " ");
            if (name && value) {
                add_tag(name, value);
            }
        } else if (line[0] == '>') {
            printf("Metadata:\n");
            print_tags();
            num_tags = 0;
        }
    }
    return 0;
}