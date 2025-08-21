//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_TAGS 100

typedef struct {
    char tag[MAX_LINE_LENGTH];
    char content[MAX_LINE_LENGTH];
} tag_t;

tag_t tags[MAX_NUM_TAGS];
int num_tags = 0;

char line[MAX_LINE_LENGTH];

void add_tag(char* tag_name, char* content) {
    if (num_tags >= MAX_NUM_TAGS) {
        printf("Error: Too many tags.\n");
        exit(1);
    }
    strcpy(tags[num_tags].tag, tag_name);
    strcpy(tags[num_tags].content, content);
    num_tags++;
}

void print_tags() {
    for (int i = 0; i < num_tags; i++) {
        printf("<%s>%s</%s>\n", tags[i].tag, tags[i].content, tags[i].tag);
    }
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Cannot open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char* start_tag = strstr(line, "<");
        if (start_tag!= NULL) {
            char* end_tag = strstr(start_tag, ">");
            if (end_tag!= NULL) {
                char* tag_name = malloc(end_tag - start_tag + 1);
                strncpy(tag_name, start_tag + 1, end_tag - start_tag - 1);
                tag_name[end_tag - start_tag - 1] = '\0';

                char* content_start = end_tag + 1;
                char* content_end = strstr(content_start, "</");
                if (content_end!= NULL) {
                    char* content = malloc(content_end - content_start + 1);
                    strncpy(content, content_start, content_end - content_start - 1);
                    content[content_end - content_start - 1] = '\0';

                    add_tag(tag_name, content);
                }
            }
        }
    }

    fclose(file);
    print_tags();

    return 0;
}