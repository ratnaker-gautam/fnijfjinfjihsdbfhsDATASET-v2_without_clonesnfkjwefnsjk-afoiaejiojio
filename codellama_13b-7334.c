//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: shocked
/*
 * HTML beautifier example program in a shocked style
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file.html>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        printf("Failed to open file %s\n", argv[1]);
        return 1;
    }

    char buf[BUFSIZE];
    while (fgets(buf, BUFSIZE, fp)) {
        char *line = buf;
        char *end = buf + strlen(buf);
        char *tag = NULL;
        char *attrs = NULL;
        char *content = NULL;

        while (line < end) {
            // Parse the tag
            tag = line;
            while (*line != '>') {
                line++;
            }
            *line++ = '\0';

            // Parse the attributes
            attrs = line;
            while (*line != '>') {
                line++;
            }
            *line++ = '\0';

            // Parse the content
            content = line;
            while (*line != '<') {
                line++;
            }
            *line++ = '\0';

            // Print the tag, attributes, and content
            printf("<%s", tag);
            if (attrs) {
                printf(" %s", attrs);
            }
            printf(">%s</%s>", content, tag);
        }
    }

    fclose(fp);
    return 0;
}