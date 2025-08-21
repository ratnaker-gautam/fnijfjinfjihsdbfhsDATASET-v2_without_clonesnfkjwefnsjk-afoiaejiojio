//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to beautify HTML code
void beautify_html(char *html_code) {
    int i, j;
    char *tag_start, *tag_end;

    // Find all the opening tags
    for (i = 0; html_code[i]; i++) {
        if (html_code[i] == '<') {
            tag_start = &html_code[i];
            while (html_code[i]!= '>' && html_code[i]!= '\0') {
                i++;
            }
            tag_end = &html_code[i];
            // Add line breaks before and after the tag
            for (j = i; j > tag_start - html_code; j--) {
                html_code[j] = '\n';
            }
            i++;
            while (i < tag_end - html_code) {
                html_code[i] = '\t';
                i++;
            }
        }
    }
}

int main() {
    char html_code[100000];

    // Read HTML code from a file
    FILE *fp = fopen("example.html", "r");
    if (fp == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }
    fgets(html_code, sizeof(html_code), fp);
    fclose(fp);

    // Beautify the HTML code
    beautify_html(html_code);

    // Write the beautified code to a new file
    fp = fopen("beautified.html", "w");
    if (fp == NULL) {
        printf("Error: Unable to create file.\n");
        exit(1);
    }
    fprintf(fp, "%s", html_code);
    fclose(fp);

    printf("HTML code has been beautified and saved to beautified.html.\n");

    return 0;
}