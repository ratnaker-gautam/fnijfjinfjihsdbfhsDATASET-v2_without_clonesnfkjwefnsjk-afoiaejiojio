//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to remove leading and trailing whitespaces from a string
char* trim(char* str) {
    char* p = str;
    while (*p && isspace(*p)) p++;
    char* q = p + strlen(p) - 1;
    while (q >= p && isspace(*q)) q--;
    *++q = '\0';
    return p;
}

// Function to indent a line of HTML code
char* indent(char* line, int level) {
    char* indented_line = malloc(strlen(line) + level + 1);
    memset(indented_line, ' ', level);
    strcpy(indented_line + level, line);
    return indented_line;
}

// Function to beautify a line of HTML code
char* beautify(char* line) {
    line = trim(line);
    if (strlen(line) == 0) return line;
    if (line[0] == '<') {  // Opening tag
        int level = 0;
        char* tag = strtok(line + 1, " >");
        while (tag) {
            if (tag[0] != '/') level++;
            else level--;
            tag = strtok(NULL, " >");
        }
        return indent(line, level);
    } else {  // Text or closing tag
        return indent(line, 0);
    }
}

// Function to beautify an HTML document
char* beautify_html(char* html) {
    char* lines[1024];
    int num_lines = 0;
    char* line = strtok(html, "\n");
    while (line) {
        lines[num_lines++] = beautify(line);
        line = strtok(NULL, "\n");
    }
    char* beautified_html = malloc(1024 * 1024);
    strcpy(beautified_html, lines[0]);
    for (int i = 1; i < num_lines; i++) {
        strcat(beautified_html, "\n");
        strcat(beautified_html, lines[i]);
    }
    return beautified_html;
}

int main() {
    char* html = "<html>\n<head>\n<title>A Futuristic Website</title>\n</head>\n<body>\n<h1>Hello, World!</h1>\n<p>This is a futuristic website.</p>\n</body>\n</html>";
    char* beautified_html = beautify_html(html);
    printf("%s", beautified_html);
    return 0;
}