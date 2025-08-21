//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFSIZE 4096

int main(int argc, char *argv[]) {
    char *html, *buf, *p, *q;
    int len, i;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <html file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Read the HTML file into a buffer
    if (!(html = malloc(BUFSIZE))) {
        fprintf(stderr, "Error: Could not allocate memory for HTML buffer\n");
        return EXIT_FAILURE;
    }
    if (!(buf = malloc(BUFSIZE))) {
        fprintf(stderr, "Error: Could not allocate memory for buffer\n");
        free(html);
        return EXIT_FAILURE;
    }
    len = 0;
    while (fgets(buf, BUFSIZE, stdin)) {
        if (len + strlen(buf) >= BUFSIZE) {
            if (!(html = realloc(html, len + strlen(buf) + BUFSIZE))) {
                fprintf(stderr, "Error: Could not reallocate memory for HTML buffer\n");
                free(html);
                free(buf);
                return EXIT_FAILURE;
            }
        }
        strcpy(html + len, buf);
        len += strlen(buf);
    }
    free(buf);

    // Beautify the HTML
    p = html;
    q = html;
    while (*p) {
        if (*p == '<') {
            // Copy the tag to the output buffer
            while (*p && *p != '>') {
                *q++ = *p++;
            }
            if (*p == '>') {
                *q++ = *p++;
            }
        } else if (*p == '&') {
            // Copy the entity to the output buffer
            while (*p && *p != ';') {
                *q++ = *p++;
            }
            if (*p == ';') {
                *q++ = *p++;
            }
        } else {
            // Copy the text to the output buffer
            while (*p && *p != '<' && *p != '&') {
                *q++ = *p++;
            }
        }
    }
    *q = '\0';

    // Print the beautified HTML to stdout
    printf("%s", html);

    // Free the allocated memory
    free(html);

    return EXIT_SUCCESS;
}