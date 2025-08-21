//Falcon2-11B DATASET v1.0 Category: HTML beautifier ; Style: visionary
#include <stdio.h>
#include <string.h>

#define MAX_HTML_LENGTH 100000

void beautify(char* input, char* output) {
    int length = strlen(input);
    if (length > MAX_HTML_LENGTH) {
        printf("HTML code is too long, please reduce it to a maximum of %d characters.\n", MAX_HTML_LENGTH);
        return;
    }

    char* result = malloc(length * sizeof(char));
    strcpy(result, input);

    char* start = strstr(result, "<html>");
    char* end = strstr(result, "</html>");
    if (start!= NULL && end!= NULL) {
        start += 6;
        end -= 7;
        strncpy(output, start, end - start);
        output[end - start] = '\0';
    }

    start = strstr(result, "<body>");
    end = strstr(result, "</body>");
    if (start!= NULL && end!= NULL) {
        start += 6;
        end -= 7;
        strncpy(output, start, end - start);
        output[end - start] = '\0';
    }

    start = strstr(result, "<head>");
    end = strstr(result, "</head>");
    if (start!= NULL && end!= NULL) {
        start += 6;
        end -= 7;
        strncpy(output, start, end - start);
        output[end - start] = '\0';
    }

    start = strstr(result, "<title>");
    end = strstr(result, "</title>");
    if (start!= NULL && end!= NULL) {
        start += 8;
        end -= 8;
        strncpy(output, start, end - start);
        output[end - start] = '\0';
    }

    printf("%s\n", output);
}

int main() {
    char* input = "<html>\n<head>\n<title>My Website</title>\n</head>\n<body>\n<h1>Welcome to My Website</h1>\n<p>This is a sample website created using HTML.</p>\n</body>\n</html>";
    char* output = "<!DOCTYPE html>\n<html>\n<head>\n<title>My Website</title>\n</head>\n<body>\n<h1>Welcome to My Website</h1>\n<p>This is a sample website created using HTML.</p>\n</body>\n</html>";

    beautify(input, output);
    return 0;
}