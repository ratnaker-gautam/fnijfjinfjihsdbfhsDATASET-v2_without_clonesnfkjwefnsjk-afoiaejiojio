//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

void beautify_html(FILE *input, FILE *output) {
    char line[MAX_LINE_LENGTH];
    int indent = 0;
    int in_tag = 0;

    while (fgets(line, sizeof(line), input)) {
        char *ptr = line;
        while (*ptr) {
            // Check for opening tags
            if (*ptr == '<' && *(ptr+1) != '/') {
                fprintf(output, "%*s%s", indent * 2, "", ptr); // Indent before the tag
                in_tag = 1;
                indent++;
            } else if (*ptr == '<' && *(ptr+1) == '/') {
                indent--;
                fprintf(output, "%*s%s", indent * 2, "", ptr); // Indent before the closing tag
                in_tag = 1;
            } else if (*ptr == '>') {
                fprintf(output, "%s", ptr); // Print the closing of the tag
                in_tag = 0;
                break;
            } else {
                if (!in_tag && ptr == line) {
                    // Print line with indent at start
                    fprintf(output, "%*s", indent * 2, "");
                }
                fputc(*ptr, output);
            }
            ptr++;
        }
        
        // Add a newline for each line read
        if (!in_tag) {
            fprintf(output, "\n");
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input_file.html> <output_file.html>\n", argv[0]);
        return 1;
    }
    
    FILE *input_file = fopen(argv[1], "r");
    if (!input_file) {
        perror("Error opening input file");
        return 1;
    }
    
    FILE *output_file = fopen(argv[2], "w");
    if (!output_file) {
        perror("Error opening output file");
        fclose(input_file);
        return 1;
    }

    beautify_html(input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    printf("HTML beautification completed successfully!\n");
    return 0;
}