//MISTRAL-7B DATASET v1.0 Category: Cat Language Translator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MEow "mew mew\n"

void translateComment(char *comment) {
    size_t len = strlen(comment);

    if (len >= 2 && comment[0] == '*' && comment[len - 1] == '*') {
        printf("%s", MEow);
        for (size_t i = 0; i < len - 2; ++i) {
            if (comment[i] == '*') {
                printf("purr...");
            } else {
                putchar(comment[i]);
            }
        }
        putchar('\n');
    } else {
        fputs(comment, stdout);
    }
}

int main() {
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t pos = 0;
        char *commentStart = NULL;

        // Find the beginning of the comment
        while ((commentStart = strchr(line, '*')) != NULL) {
            if (commentStart[1] != '/') {
                fprintf(stderr, "Invalid comment at line %d: %s\n", __LINE__, line);
                return 1;
            }

            pos = commentStart - line;
            break;
        }

        if (commentStart == NULL) {
            fputs(line, stdout);
            continue;
        }

        // Translate the comment and print the rest of the line
        translateComment(&line[pos]);
        fputs(&line[pos + 2], stdout);
    }

    return 0;
}