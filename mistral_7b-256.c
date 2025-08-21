//MISTRAL-7B DATASET v1.0 Category: HTML beautifier ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define TAB_SIZE 4

int tab_count = 0;
char line[MAX_LINE_LENGTH];

void indent() {
    int i;
    for (i = 0; i < tab_count * TAB_SIZE; i++) {
        putchar(' ');
    }
}

void process_token(char *token) {
    if (strcmp(token, "<") == 0) {
        indent();
        putchar('<');
    } else if (strcmp(token, "/") == 0 && strlen(line) > 0 && line[0] != '/') {
        int i;
        for (i = 1; line[i] != 0 && line[i] != '>'; i++) {
            putchar(line[i]);
        }
        putchar('>');
        if (line[0] == '/') {
            tab_count--;
        }
        memset(line, 0, MAX_LINE_LENGTH);
    } else if (strcmp(token, ">") == 0 && strlen(line) > 0) {
        int i;
        for (i = 0; line[i] != 0; i++) {
            putchar(line[i]);
        }
        memset(line, 0, MAX_LINE_LENGTH);
        putchar('>');
    } else {
        int i;
        for (i = 0; line[i] != 0; i++) {
            putchar(line[i]);
        }
        strcat(line, token);
        strcat(line, " ");
    }
}

void beautify_html(char *html) {
    char *token = strtok(html, " \t\r\n");
    while (token != NULL) {
        process_token(token);
        token = strtok(NULL, " \t\r\n");
    }
    putchar('\n');
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <html_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    char c;
    int in_comment = 0;
    while ((c = fgetc(file)) != EOF) {
        putchar(c);
        if (c == '<') {
            tab_count++;
        } else if (c == '>' && in_comment == 0) {
            beautify_html(&line);
        } else if (c == '/' && in_comment == 0 && line[0] == '*') {
            in_comment = 1;
        } else if (c == '*' && in_comment == 1 && line[0] == '/') {
            in_comment = 0;
        }
        memmove(line + 1, &line[0], strlen(&line[0]) + 1);
        line[0] = c;
    }

    fclose(file);
    return 0;
}