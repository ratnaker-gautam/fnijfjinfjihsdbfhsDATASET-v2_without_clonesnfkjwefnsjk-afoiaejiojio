//Falcon2-11B DATASET v1.0 Category: Syntax parsing ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_c(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(1);
    }

    char line[256];
    char *function_declarations = NULL;
    size_t num_declarations = 0;
    char current_line[256];
    char current_function[256];
    int in_function_definition = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (line[0] == '#') {
            continue;
        }

        if (line[0] == '/' && line[1] == '*') {
            continue;
        }

        if (line[0] == '/' && line[1] == '/') {
            continue;
        }

        if (line[0] == '*' && line[1] == '/') {
            continue;
        }

        if (line[0] == '\"') {
            strncpy(current_line, line, sizeof(current_line));
            current_line[sizeof(current_line) - 1] = '\0';
            if (strstr(current_line, "#include")!= NULL) {
                char *file_name = strtok(current_line, " \n");
                while (file_name!= NULL) {
                    function_declarations = realloc(function_declarations, (num_declarations + 1) * sizeof(char*));
                    function_declarations[num_declarations] = strdup(file_name);
                    file_name = strtok(NULL, " \n");
                }
            } else {
                strncpy(current_function, line, sizeof(current_function));
                current_function[sizeof(current_function) - 1] = '\0';
                if (strstr(current_function, "void")!= NULL ||
                    strstr(current_function, "int")!= NULL ||
                    strstr(current_function, "char")!= NULL) {
                    function_declarations = realloc(function_declarations, (num_declarations + 1) * sizeof(char*));
                    function_declarations[num_declarations] = strdup(current_function);
                    num_declarations++;
                }
            }
        } else if (line[0] == '{') {
            in_function_definition = 1;
        } else if (in_function_definition == 1) {
            if (line[0] == '}') {
                in_function_definition = 0;
                function_declarations = realloc(function_declarations, (num_declarations + 1) * sizeof(char*));
                function_declarations[num_declarations] = strdup("{ ");
                num_declarations++;
            } else {
                strncpy(current_function, line, sizeof(current_function));
                current_function[sizeof(current_function) - 1] = '\0';
                function_declarations = realloc(function_declarations, (num_declarations + 1) * sizeof(char*));
                function_declarations[num_declarations] = strdup(current_function);
                num_declarations++;
            }
        }
    }

    fclose(fp);

    for (size_t i = 0; i < num_declarations; i++) {
        printf("%s\n", function_declarations[i]);
    }
}

int main() {
    parse_c("input.c");
    return 0;
}