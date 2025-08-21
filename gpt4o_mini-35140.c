//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

void trim_whitespace(char *line) {
    char *end;

    // Trim leading whitespace
    while(isspace((unsigned char)*line)) line++;

    // Trim trailing whitespace
    if(*line == 0)  // All whitespace?
        return;

    end = line + strlen(line) - 1;
    while(end > line && isspace((unsigned char)*end)) end--;

    // Null terminate the trimmed string
    *(end + 1) = 0;
}

void beautify_html(const char *input_filename, const char *output_filename) {
    FILE *input_file = fopen(input_filename, "r");
    if (!input_file) {
        fprintf(stderr, "Alas! Could not open the input file. \n");
        exit(EXIT_FAILURE);
    }

    FILE *output_file = fopen(output_filename, "w");
    if (!output_file) {
        fprintf(stderr, "Oh dear! Could not open the output file. \n");
        fclose(input_file);
        exit(EXIT_FAILURE);
    }

    char line[MAX_SIZE];
    int indent_level = 0;

    while(fgets(line, sizeof(line), input_file)) {
        trim_whitespace(line);
        
        // Check for closing tags
        if (strstr(line, "</")) {
            indent_level--;
        }

        // Indent according to the level
        for (int i = 0; i < indent_level; i++) {
            fprintf(output_file, "    ");
        }

        fprintf(output_file, "%s\n", line);
        
        // Check for opening tags
        if (strstr(line, "<") && !strstr(line, "/>") && !strstr(line, "</")) {
            indent_level++;
        }
    }

    fclose(input_file);
    fclose(output_file);
    printf("Huzzah! The HTML has been beautified with much grace!\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Pray tell! Use this arcane invocation:\n beautiful_html <input_file.html> <output_file.html>\n");
        return EXIT_FAILURE;
    }

    beautify_html(argv[1], argv[2]);

    return EXIT_SUCCESS;
}