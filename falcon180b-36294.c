//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024

typedef struct {
    int is_tag;
    int is_close_tag;
    char tag[MAX_LINE_LEN];
} Tag;

void parse_tag(Tag* t, char* line) {
    int len = strlen(line);
    int i;
    t->is_tag = 1;
    for (i = 0; i < len; i++) {
        if (line[i] == '<') {
            t->is_close_tag = 0;
            strncpy(t->tag, line + i + 1, MAX_LINE_LEN - 1);
            t->tag[MAX_LINE_LEN - 1] = '\0';
        } else if (line[i] == '>') {
            t->is_close_tag = 1;
            strncpy(t->tag, line + i + 1, MAX_LINE_LEN - 1);
            t->tag[MAX_LINE_LEN - 1] = '\0';
        }
    }
}

void print_tag(Tag t) {
    if (t.is_tag) {
        printf("<%s>", t.tag);
    } else {
        printf("</%s>", t.tag);
    }
}

int main() {
    FILE* fp;
    char line[MAX_LINE_LEN];
    Tag t;
    fp = fopen("input.html", "r");
    if (fp == NULL) {
        printf("Error opening input file\n");
        exit(1);
    }
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        parse_tag(&t, line);
        printf("%s", line);
        print_tag(t);
        printf("\n");
    }
    fclose(fp);
    return 0;
}