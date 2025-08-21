//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: mind-bending
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TAGS 100

struct tag {
    char *name;
    char *value;
};

struct html_beautifier {
    char *input;
    char *output;
    int input_length;
    int output_length;
    int tags_length;
    struct tag tags[MAX_TAGS];
};

void html_beautifier_init(struct html_beautifier *beautifier, char *input) {
    beautifier->input = input;
    beautifier->input_length = strlen(input);
    beautifier->output = malloc(beautifier->input_length * 2);
    beautifier->output_length = 0;
    beautifier->tags_length = 0;
}

void html_beautifier_free(struct html_beautifier *beautifier) {
    free(beautifier->output);
    for (int i = 0; i < beautifier->tags_length; i++) {
        free(beautifier->tags[i].name);
        free(beautifier->tags[i].value);
    }
}

int html_beautifier_parse_tag(struct html_beautifier *beautifier, char *tag) {
    char *name = strtok(tag, " ");
    char *value = strtok(NULL, ">");
    if (name == NULL || value == NULL) {
        return -1;
    }
    beautifier->tags[beautifier->tags_length].name = strdup(name);
    beautifier->tags[beautifier->tags_length].value = strdup(value);
    beautifier->tags_length++;
    return 0;
}

void html_beautifier_beautify(struct html_beautifier *beautifier) {
    char *input = beautifier->input;
    char *output = beautifier->output;
    int input_length = beautifier->input_length;
    int output_length = beautifier->output_length;
    int tags_length = beautifier->tags_length;
    int i, j, k;
    for (i = 0; i < input_length; i++) {
        char c = input[i];
        if (c == '<') {
            int tag_length = 0;
            while (i + tag_length < input_length && input[i + tag_length] != '>') {
                tag_length++;
            }
            char *tag = malloc(tag_length + 1);
            memcpy(tag, input + i + 1, tag_length);
            tag[tag_length] = '\0';
            html_beautifier_parse_tag(beautifier, tag);
            free(tag);
            i += tag_length;
        } else {
            output[output_length++] = c;
        }
    }
    beautifier->output_length = output_length;
}

void html_beautifier_print(struct html_beautifier *beautifier) {
    printf("%s", beautifier->output);
}

int main() {
    char *html = "<html><head><title>HTML Beautifier</title></head><body><h1>Hello, world!</h1></body></html>";
    struct html_beautifier beautifier;
    html_beautifier_init(&beautifier, html);
    html_beautifier_beautify(&beautifier);
    html_beautifier_print(&beautifier);
    html_beautifier_free(&beautifier);
    return 0;
}