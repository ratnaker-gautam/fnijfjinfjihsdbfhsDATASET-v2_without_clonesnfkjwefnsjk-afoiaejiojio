//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *keyword;
    char *replacement;
} KeywordReplace;

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    int num_keywords = 0;
    KeywordReplace *keywords = NULL;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f");
        while (token!= NULL) {
            if (isalpha(token[0])) {
                num_keywords++;
                keywords = realloc(keywords, sizeof(KeywordReplace) * num_keywords);
                keywords[num_keywords - 1].keyword = strdup(token);
                keywords[num_keywords - 1].replacement = "";
            }
            token = strtok(NULL, " \t\n\r\f");
        }
    }

    fclose(input_file);

    for (int i = 0; i < num_keywords; i++) {
        printf("Enter replacement for keyword '%s': ", keywords[i].keyword);
        scanf("%s", keywords[i].replacement);
    }

    rewind(input_file);

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f");
        while (token!= NULL) {
            for (int i = 0; i < num_keywords; i++) {
                if (strcmp(token, keywords[i].keyword) == 0) {
                    fprintf(output_file, "%s", keywords[i].replacement);
                } else {
                    fprintf(output_file, "%s ", token);
                }
            }
            token = strtok(NULL, " \t\n\r\f");
        }
        fprintf(output_file, "\n");
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}