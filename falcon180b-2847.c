//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 100

typedef struct {
    char *keyword;
    char *value;
} Metadata;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    char *token;
    Metadata metadata[MAX_TOKENS];
    int num_metadata = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (num_metadata >= MAX_TOKENS) {
                printf("Error: Too many metadata.\n");
                fclose(fp);
                return 1;
            }

            if (strcmp(token, "title") == 0) {
                metadata[num_metadata].keyword = strdup("title");
                metadata[num_metadata].value = strdup(token);
            } else if (strcmp(token, "author") == 0) {
                metadata[num_metadata].keyword = strdup("author");
                metadata[num_metadata].value = strdup(token);
            } else if (strcmp(token, "date") == 0) {
                metadata[num_metadata].keyword = strdup("date");
                metadata[num_metadata].value = strdup(token);
            } else {
                printf("Error: Invalid metadata keyword.\n");
                fclose(fp);
                return 1;
            }

            token = strtok(NULL, " ");
            num_metadata++;
        }
    }

    fclose(fp);

    printf("Metadata:\n");
    for (int i = 0; i < num_metadata; i++) {
        printf("%s: %s\n", metadata[i].keyword, metadata[i].value);
    }

    for (int i = 0; i < num_metadata; i++) {
        free(metadata[i].keyword);
        free(metadata[i].value);
    }

    return 0;
}