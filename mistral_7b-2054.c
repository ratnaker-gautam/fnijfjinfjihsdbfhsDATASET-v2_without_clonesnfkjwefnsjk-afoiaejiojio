//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 256

typedef struct {
    char name[MAX_SIZE];
    int line;
    int col;
} Metadata;

void extract_metadata(char *code, Metadata *metadata) {
    int i = 0, j = 0, k = 0;
    char token[MAX_SIZE];

    while (code[i] != '\0') {
        if (isspace(code[i])) {
            if (token[j] != '\0') {
                token[j] = '\0';
                j = 0;

                if (strcmp(token, "const") == 0) {
                    i++;
                    while (isalnum(code[i])) {
                        metadata->name[k++] = code[i++];
                    }
                    metadata->name[k] = '\0';
                    metadata->line = __LINE__;
                    metadata->col = i;
                    return;
                }
            }
            i++;
            continue;
        }

        token[j++] = code[i++];
    }

    metadata->name[0] = '\0';
}

int main() {
    char code[1024] = "int main() {\n\tconst int a = 10;\n\tconst char *str = \"Hello World\";\n\treturn 0;\n}";
    Metadata metadata;

    extract_metadata(code, &metadata);

    printf("Name: %s\n", metadata.name);
    printf("Line: %d\n", metadata.line);
    printf("Column: %d\n", metadata.col);

    return 0;
}