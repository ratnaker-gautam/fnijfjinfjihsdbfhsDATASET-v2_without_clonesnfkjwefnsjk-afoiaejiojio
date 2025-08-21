//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXLINE 1024

int main(int argc, char *argv[])
{
    char line[MAXLINE];
    int lineno = 1;
    int nwords = 0;
    int nchars = 0;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, MAXLINE, fp) != NULL) {
        lineno++;
        nwords += countwords(line);
        nchars += strlen(line);
    }

    fclose(fp);

    printf("Filename: %s\n", argv[1]);
    printf("Lines: %d\n", lineno);
    printf("Words: %d\n", nwords);
    printf("Characters: %d\n", nchars);

    return EXIT_SUCCESS;
}

int countwords(char *line)
{
    int nwords = 0;
    char *word = strtok(line, " ");

    while (word != NULL) {
        nwords++;
        word = strtok(NULL, " ");
    }

    return nwords;
}