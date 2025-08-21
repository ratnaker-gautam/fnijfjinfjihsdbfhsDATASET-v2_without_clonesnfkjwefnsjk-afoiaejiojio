//Falcon2-11B DATASET v1.0 Category: HTML beautifier ; Style: active
#include <stdio.h>

void beautify_html(const char *input_html, char *output_html) {
    const char *html_start = "<!DOCTYPE html>";
    const char *html_end = "</html>";
    const char *tag_start = "<";
    const char *tag_end = ">";
    const char *tag_content_start = "<";
    const char *tag_content_end = ">";
    const char *space = " ";

    int tag_count = 0;
    int content_count = 0;
    int open_tag_count = 0;
    int close_tag_count = 0;

    const char *cur_tag = strtok(input_html, space);
    while (cur_tag!= NULL) {
        if (cur_tag[0] == '<') {
            if (cur_tag[1] == '/') {
                open_tag_count--;
                close_tag_count++;
            } else {
                open_tag_count++;
                close_tag_count = 0;
            }
            if (open_tag_count == 0 && close_tag_count == 0) {
                cur_tag = strtok(NULL, space);
                continue;
            }

            const char *cur_content = strtok(NULL, space);
            if (cur_content!= NULL) {
                content_count++;
                open_tag_count++;
                close_tag_count = 0;
            }

            const char *cur_tag_start = cur_tag;
            if (cur_tag[0] == '<') {
                if (cur_tag[1] == '/') {
                    cur_tag_start = cur_tag + 2;
                } else {
                    cur_tag_start = cur_tag + 1;
                }
            }

            const char *cur_tag_end = strchr(cur_tag_start, '>');
            if (cur_tag_end == NULL) {
                cur_tag_end = cur_tag_start + strlen(cur_tag_start);
            }

            char *output_tag_start = strstr(output_html, tag_start);
            char *output_tag_end = strstr(output_tag_start, tag_end);
            if (output_tag_end!= NULL) {
                *output_tag_end = '\0';
            } else {
                output_tag_end = output_tag_start + strlen(tag_start);
            }

            char *output_tag_content = strstr(output_tag_end, tag_content_start);
            if (output_tag_content!= NULL) {
                output_tag_content += strlen(tag_content_start);
            } else {
                output_tag_content = output_tag_end + strlen(tag_end);
            }

            char *output_tag_end_new = output_tag_content + strlen(cur_tag_end) - strlen(cur_tag_start);
            if (output_tag_end_new >= output_tag_end) {
                output_tag_end_new = output_tag_end;
            }

            char *output_tag_content_new = output_tag_end_new - strlen(tag_content_start);
            if (output_tag_content_new < output_tag_content) {
                output_tag_content_new = output_tag_content;
            }

            if (open_tag_count == 0) {
                *output_tag_content_new = '\n';
            }

            char *output_tag_new = output_tag_content_new - strlen(tag_start);
            if (output_tag_new < output_tag_end) {
                output_tag_new = output_tag_end;
            }

            strncpy(output_tag_new, cur_tag_start, strlen(cur_tag_start));
            strncpy(output_tag_new + strlen(cur_tag_start), cur_tag_end, strlen(cur_tag_end));
            strncpy(output_tag_new + strlen(cur_tag_start) + strlen(cur_tag_end), cur_content, strlen(cur_content));

            output_tag_new[strlen(cur_tag_start) + strlen(cur_tag_end) + strlen(cur_content)] = '\n';
            output_tag_new[strlen(cur_tag_start) + strlen(cur_tag_end) + strlen(cur_content) + 1] = '\0';

            strcpy(output_html, output_tag_new);
        }

        cur_tag = strtok(NULL, space);
    }

    strcat(output_html, html_end);

    printf("%s", output_html);
}

int main() {
    const char *input_html = "<!DOCTYPE html><html><head><title>Test</title></head><body><h1>Hello World</h1><p>This is a test.</p></body></html>";
    char *output_html = (char *)malloc(strlen(input_html) + 1);
    beautify_html(input_html, output_html);
    printf("%s", output_html);
    free(output_html);
    return 0;
}