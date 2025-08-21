//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int main(int argc, char *argv[])
{
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *p;
    char *args[32];
    int num_args;
    int i;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <boot_optimizer_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)) {
        p = strtok(line, " ");
        num_args = 0;
        while (p) {
            args[num_args++] = p;
            p = strtok(NULL, " ");
        }

        if (num_args < 3) {
            fprintf(stderr, "Invalid line: %s", line);
            continue;
        }

        printf("%s", args[0]);
        for (i = 1; i < num_args; i++) {
            printf(" %s", args[i]);
        }
        printf("\n");
    }

    fclose(fp);

    return EXIT_SUCCESS;
}