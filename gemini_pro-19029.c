//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define XML_BUFSIZE 4096

void print_node(const char *name, const char *value) {
    if (value) {
        printf("<%s>%s</%s>\n", name, value, name);
    } else {
        printf("<%s />\n", name);
    }
}

void parse_xml(const char *filename) {
    FILE *fp;
    char buf[XML_BUFSIZE];
    size_t len;
    int in_tag = 0;
    char tag[XML_BUFSIZE];
    char value[XML_BUFSIZE];
    int tag_len = 0;
    int value_len = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        return;
    }

    while ((len = fread(buf, 1, XML_BUFSIZE, fp)) > 0) {
        for (size_t i = 0; i < len; i++) {
            if (buf[i] == '<') {
                in_tag = 1;
                tag_len = 0;
            } else if (buf[i] == '>') {
                in_tag = 0;
                tag[tag_len] = '\0';
                if (tag[0] == '/') {
                    value_len = 0;
                } else {
                    print_node(tag, NULL);
                }
            } else if (in_tag) {
                tag[tag_len++] = buf[i];
            } else {
                value[value_len++] = buf[i];
            }
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parse_xml(argv[1]);

    return EXIT_SUCCESS;
}