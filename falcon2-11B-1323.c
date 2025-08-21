//Falcon2-11B DATASET v1.0 Category: HTML beautifier ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define MAX_HTML_SIZE 100000

void print_char(char c) {
    printf("%c", c);
}

void print_char_n(char c, int n) {
    for (int i = 0; i < n; i++) {
        printf("%c", c);
    }
}

void print_line(char* line, int line_length) {
    printf("%s", line);
    printf("\n");
}

void print_line_n(char* line, int line_length, int n) {
    for (int i = 0; i < n; i++) {
        printf("%s", line);
    }
    printf("\n");
}

void print_html(char* html, int html_size) {
    char line[MAX_LINE_LENGTH];
    int line_length = 0;
    int n = 0;

    while (html_size > 0) {
        char c = html[html_size - 1];
        if (c == '\n') {
            n++;
            line_length = 0;
        } else {
            line_length++;
        }
        html_size--;
    }

    print_line(line, line_length);

    for (int i = 0; i < html_size; i++) {
        char c = html[i];
        if (c == '\n' || c == '<' || c == '>' || c == '&') {
            print_line_n(line, line_length, n);
            print_line(line, line_length);
            n = 0;
        } else {
            print_char(c);
            line_length++;
        }
    }

    print_line_n(line, line_length, n);
    print_line(line, line_length);
}

int main() {
    char html[MAX_HTML_SIZE];
    int html_size = 0;

    printf("Enter the HTML content:\n");
    fgets(html, MAX_HTML_SIZE, stdin);
    html_size = strlen(html);

    print_html(html, html_size);

    return 0;
}