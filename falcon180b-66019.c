//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

typedef struct {
    char *name;
    int size;
    struct metadata *next;
} metadata;

metadata *read_metadata(FILE *fp) {
    char line[MAX_LINE_SIZE];
    char *name = NULL;
    int size = 0;
    metadata *head = NULL;
    metadata *cur = NULL;

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        if (strncmp(line, "name=", 5) == 0) {
            name = strdup(line + 5);
        } else if (strncmp(line, "size=", 5) == 0) {
            size = atoi(line + 5);
        } else if (name!= NULL && size!= 0) {
            cur = (metadata *) malloc(sizeof(metadata));
            cur->name = name;
            cur->size = size;
            cur->next = head;
            head = cur;
            name = NULL;
            size = 0;
        }
    }

    if (name!= NULL && size!= 0) {
        cur = (metadata *) malloc(sizeof(metadata));
        cur->name = name;
        cur->size = size;
        cur->next = head;
        head = cur;
    }

    return head;
}

void print_metadata(metadata *head) {
    while (head!= NULL) {
        printf("%s (%d bytes)\n", head->name, head->size);
        head = head->next;
    }
}

int main(int argc, char **argv) {
    FILE *fp;
    metadata *head = NULL;

    if (argc!= 2) {
        printf("Usage: %s <metadata file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    head = read_metadata(fp);
    print_metadata(head);

    fclose(fp);
    return 0;
}