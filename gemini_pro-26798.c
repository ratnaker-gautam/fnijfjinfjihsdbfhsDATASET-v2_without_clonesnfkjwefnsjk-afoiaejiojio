//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 4

typedef struct {
    char *html;
    int length;
    char *beautified;
} html_beautifier_args;

void *html_beautifier(void *args) {
    html_beautifier_args *args_ptr = (html_beautifier_args *)args;

    char *html = args_ptr->html;
    int length = args_ptr->length;
    char *beautified = malloc(length * 2);

    int i, j, k;
    char c, d;

    i = 0;
    j = 0;
    k = 0;
    while (i < length) {
        c = html[i];
        if (c == '<') {
            beautified[j++] = c;
            i++;
            c = html[i];
            if (c == '/') {
                beautified[j++] = c;
                i++;
                c = html[i];
                while (c != '>') {
                    beautified[j++] = c;
                    i++;
                    c = html[i];
                }
            } else {
                while (c != '>') {
                    beautified[j++] = c;
                    i++;
                    c = html[i];
                }
            }
        } else if (c == '&') {
            beautified[j++] = c;
            i++;
            c = html[i];
            while (c != ';') {
                beautified[j++] = c;
                i++;
                c = html[i];
            }
        } else if (c == '\n' || c == '\r' || c == '\t') {
            i++;
        } else {
            beautified[j++] = c;
            i++;
        }
    }

    beautified[j] = '\0';

    args_ptr->beautified = beautified;

    return NULL;
}

int main() {
    char *html = "<html>\n<head>\n<title>HTML Beautifier</title>\n</head>\n<body>\n<h1>Hello, world!</h1>\n</body>\n</html>";
    int length = strlen(html);

    html_beautifier_args args[MAX_THREADS];

    pthread_t threads[MAX_THREADS];

    int i;
    for (i = 0; i < MAX_THREADS; i++) {
        args[i].html = html;
        args[i].length = length;
        args[i].beautified = NULL;

        pthread_create(&threads[i], NULL, html_beautifier, &args[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        printf("%s\n", args[i].beautified);

        free(args[i].beautified);
    }

    return 0;
}