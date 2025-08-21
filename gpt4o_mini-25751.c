//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TAG_LENGTH 256
#define MAX_ATTR_LENGTH 512

typedef struct {
    int indent_size;
    int sort_attributes;
} Config;

void trim_whitespace(char *str) {
    char *end;

    // Trim leading whitespace
    while (isspace((unsigned char)*str)) str++;

    // Trim trailing whitespace
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    // Null terminate string after the last non-whitespace character
    *(end + 1) = '\0';
}

int compare(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

void sort_attributes(char *attr_line) {
    char *attributes[128];
    int count = 0;
    char *token = strtok(attr_line, " ");
    
    while (token != NULL) {
        attributes[count++] = token;
        token = strtok(NULL, " ");
    }
    
    qsort(attributes, count, sizeof(char *), compare);
    
    for (int i = 0; i < count; i++) {
        printf("%s%s", attributes[i], (i == count - 1) ? "" : " ");
    }
}

void beautify_html(const char *html, Config config) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    int i = 0;

    while (html[i] != '\0') {
        if (html[i] == '<') {
            // Print the indentation
            for (int j = 0; j < indent_level * config.indent_size; j++) {
                putchar(' ');
            }

            // Check if it's a closing tag
            if (html[i + 1] == '/') {
                indent_level--;
            }

            // Find the end of the tag
            int j = 0;
            while (html[i] != '>' && html[i] != '\0') {
                line[j++] = html[i++];
            }
            line[j++] = html[i]; // Add the closing '>'
            line[j] = '\0';

            // Trim line and handle attributes
            trim_whitespace(line);
            if (config.sort_attributes) {
                char *attr_start = strchr(line, ' ');
                if (attr_start) {
                    *attr_start = '\0'; // Terminate the tag name
                    printf("%s ", line);
                    sort_attributes(attr_start + 1);
                    printf("\n");
                } else {
                    printf("%s\n", line);
                }
            } else {
                printf("%s\n", line);
            }

            // Increment indent level for opening tags
            if (html[i - 1] != '/') {
                indent_level++;
            }
        } else {
            // Regular text content
            int j = 0;
            while (html[i] != '<' && html[i] != '\0') {
                line[j++] = html[i++];
            }
            line[j] = '\0';
            trim_whitespace(line);

            if (strlen(line) > 0) {
                for (int k = 0; k < indent_level * config.indent_size; k++) {
                    putchar(' ');
                }
                printf("%s\n", line);
            }
            continue; // Go back to the loop
        }
        i++;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <html_file>\n", argv[0]);
        return 1;
    }
    
    Config config;
    config.indent_size = 4; // Default indentation size
    config.sort_attributes = 1; // Default sort attributes

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    char html[MAX_LINE_LENGTH * 100]; // Assume up to 100 lines
    size_t html_size = fread(html, sizeof(char), sizeof(html) - 1, file);
    fclose(file);
    
    html[html_size] = '\0'; // Null terminate

    beautify_html(html, config);
    return 0;
}