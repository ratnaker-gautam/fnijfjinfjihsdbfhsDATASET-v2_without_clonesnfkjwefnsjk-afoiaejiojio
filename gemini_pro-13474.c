//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *data;
    int len;
} string;

string *
string_new(const char *str) {
    string *s = malloc(sizeof(string));
    s->data = malloc(strlen(str) + 1);
    strcpy(s->data, str);
    s->len = strlen(str);
    return s;
}

void
string_free(string *s) {
    free(s->data);
    free(s);
}

void
string_print(string *s) {
    printf("%s", s->data);
}

int
main(int argc, char **argv) {
    string *html = string_new("<html><head><title>Hello</title></head><body><h1>Hello, world!</h1></body></html>");
    string *beautified = string_new("");

    for (int i = 0; i < html->len; i++) {
        if (html->data[i] == '<') {
            string_print(beautified);
            printf("\n<");
            i++;
            while (html->data[i] != '>') {
                printf("%c", html->data[i]);
                i++;
            }
            printf(">\n");
        } else {
            printf("%c", html->data[i]);
        }
    }

    string_free(html);
    string_free(beautified);
    return 0;
}