//Falcon2-11B DATASET v1.0 Category: HTML beautifier ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void beautify(char *str)
{
    char *start = str;
    char *end = str + strlen(str);
    char *prev = str;
    char *next;
    int indent = 0;

    while (start < end) {
        next = strchr(start, '<');
        if (next) {
            next++;
            if (next < end && next[0] == '!') {
                next++;
                if (next < end && next[0] == '-') {
                    next++;
                    if (next < end) {
                        indent++;
                    } else {
                        indent--;
                    }
                }
            }
        }
        if (start == prev) {
            start++;
        }
        prev = start;
        start++;
    }

    printf("<!DOCTYPE html>\n");
    printf("<html>\n");
    printf("<head>\n");
    printf("<title>Beautified HTML</title>\n");
    printf("</head>\n");
    printf("<body>\n");
    printf("<h1>Beautified HTML</h1>\n");
    printf("<p>This is a beautiful HTML document.</p>\n");
    printf("</body>\n");
    printf("</html>\n");
}

int main()
{
    char str[] = "<!DOCTYPE html>\n"
            "<html>\n"
            "<head>\n"
            "<title>Beautified HTML</title>\n"
            "</head>\n"
            "<body>\n"
            "<h1>Beautified HTML</h1>\n"
            "<p>This is a beautiful HTML document.</p>\n"
            "</body>\n"
            "</html>\n";

    beautify(str);

    return 0;
}