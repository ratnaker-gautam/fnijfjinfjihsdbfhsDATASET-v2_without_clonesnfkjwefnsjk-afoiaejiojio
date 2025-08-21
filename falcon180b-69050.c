//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_TAGS 100

typedef struct {
    char tag[MAX_LINE_LENGTH];
    char attribute[MAX_LINE_LENGTH];
    char value[MAX_LINE_LENGTH];
    int num_spaces;
} Tag;

void addTag(Tag tags[], int numTags, char* tag, char* attribute, char* value, int numSpaces) {
    if (numTags >= MAX_NUM_TAGS) {
        printf("Error: Too many tags!\n");
        exit(1);
    }
    strcpy(tags[numTags].tag, tag);
    strcpy(tags[numTags].attribute, attribute);
    strcpy(tags[numTags].value, value);
    tags[numTags].num_spaces = numSpaces;
    numTags++;
}

void printTags(Tag tags[], int numTags) {
    for (int i = 0; i < numTags; i++) {
        printf("<%s %s=\"%s\">", tags[i].tag, tags[i].attribute, tags[i].value);
        for (int j = 0; j < tags[i].num_spaces; j++) {
            printf(" ");
        }
        printf("</%s>\n", tags[i].tag);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    Tag tags[MAX_NUM_TAGS];
    int numTags = 0;
    int inTag = 0;
    int numSpaces = 0;

    printf("Enter your HTML code:\n");
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        if (strstr(line, "<")!= NULL) {
            inTag = 1;
        } else if (strstr(line, ">")!= NULL && inTag) {
            inTag = 0;
            addTag(tags, numTags, line, "", "", numSpaces);
            numSpaces = 0;
        } else if (inTag) {
            if (strstr(line, " ")!= NULL) {
                numSpaces++;
            }
        }
    }

    if (inTag) {
        addTag(tags, numTags, line, "", "", numSpaces);
    }

    printTags(tags, numTags);

    return 0;
}