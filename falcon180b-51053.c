//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

char *html_beautify(char *input) {
    char *output = malloc(strlen(input) + 1);
    int len = 0;
    int in_tag = 0;

    strcpy(output, input);

    for (int i = 0; i < strlen(output); i++) {
        if (output[i] == '<') {
            in_tag = 1;
        } else if (output[i] == '>') {
            in_tag = 0;
        }

        if (in_tag && len > 0 && len % MAX_LINE_LENGTH == 0) {
            strcat(output, "\n");
            len = 0;
        }

        if (output[i]!= '\n') {
            len++;
        }
    }

    if (len > 0 && len % MAX_LINE_LENGTH!= 0) {
        strcat(output, "\n");
    }

    return output;
}

int main() {
    char *input =
        "<!DOCTYPE html>\n"
        "<html>\n"
        "  <head>\n"
        "    <title>Example</title>\n"
        "  </head>\n"
        "  <body>\n"
        "    <h1>Hello, world!</h1>\n"
        "    <p>Lorem ipsum dolor sit amet, consectetur adipiscing elit. "
        "    Sed ut tellus vel ipsum auctor feugiat quis non massa. "
        "    Nulla facilisi. Fusce non elit ac nunc bibendum eleifend. "
        "    Fusce vel justo tincidunt, iaculis nisi non, tincidunt nunc. "
        "    Nulla facilisi. </p>\n"
        "    <p>Nullam id semper nisi. "
        "    Fusce id tellus ac velit bibendum placerat. "
        "    Praesent vel sapien et tellus malesuada imperdiet. "
        "    Nulla facilisi. Fusce non elit ac nunc bibendum eleifend. "
        "    Fusce vel justo tincidunt, iaculis nisi non, tincidunt nunc. "
        "    Nulla facilisi.</p>\n"
        "  </body>\n"
        "</html>";

    char *output = html_beautify(input);

    printf("%s", output);

    free(output);

    return 0;
}