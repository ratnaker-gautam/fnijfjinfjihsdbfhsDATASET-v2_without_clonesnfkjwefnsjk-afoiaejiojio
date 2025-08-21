//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>

#define MAX_BUF_SIZE 1024

void print_indentation(int indentation) {
    for (int i = 0; i < indentation; i++) {
        printf("    ");
    }
}

void beautify_html(char *html, int indentation) {
    char *ptr = html;
    char *tag_start = NULL;
    char *tag_end = NULL;
    char *attr_start = NULL;
    char *attr_end = NULL;
    char *attr_name = NULL;
    char *attr_value = NULL;
    int in_tag = 0;
    int in_attr = 0;

    while (*ptr != '\0') {
        if (!in_tag && *ptr == '<') {
            tag_start = ptr;
            in_tag = 1;
        } else if (in_tag && *ptr == '>') {
            tag_end = ptr;
            in_tag = 0;

            if (strncmp(tag_start, "<!--", 4) == 0) {
                printf("%s", tag_start);
            } else if (strncmp(tag_start, "<!DOCTYPE", 9) == 0) {
                printf("%s\n", tag_start);
            } else {
                printf("%s\n", tag_start);
                print_indentation(indentation);
                printf(">\n");
            }
        } else if (in_tag && *ptr == ' ') {
            if (!in_attr) {
                attr_start = ptr;
                in_attr = 1;
            }
        } else if (in_attr && *ptr == '=') {
            attr_name = attr_start;
            attr_end = ptr;
            attr_start = NULL;
        } else if (in_attr && *ptr == '"') {
            attr_value = attr_start;
            attr_end = ptr;
            in_attr = 0;

            printf("%s=\"%s\"", attr_name, attr_value);
        } else if (in_attr && *ptr == '>') {
            attr_value = attr_start;
            in_attr = 0;

            printf("%s=\"%s\">", attr_name, attr_value);
        } else if (!in_tag && *ptr == '\n') {
            printf("\n");
        } else {
            printf("%c", *ptr);
        }

        ptr++;
    }
}

int main() {
    char html[MAX_BUF_SIZE];
    FILE *fp = fopen("input.html", "r");

    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    fread(html, MAX_BUF_SIZE, 1, fp);
    fclose(fp);

    beautify_html(html, 0);

    return 0;
}