//Falcon-180B DATASET v1.0 Category: File handling ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LEN 100
#define MAX_LINE_LEN 1000

typedef struct {
    char file_name[MAX_FILE_NAME_LEN];
    FILE *fp;
} File;

int main() {
    int num_files;
    printf("Enter the number of files you want to read: ");
    scanf("%d", &num_files);

    File files[num_files];

    for (int i = 0; i < num_files; i++) {
        printf("Enter file name for file %d: ", i+1);
        scanf("%s", files[i].file_name);
        files[i].fp = fopen(files[i].file_name, "r");
        if (files[i].fp == NULL) {
            printf("Error opening file %s\n", files[i].file_name);
            exit(1);
        }
    }

    char longest_line[MAX_LINE_LEN];
    int longest_line_len = 0;

    for (int i = 0; i < num_files; i++) {
        char line[MAX_LINE_LEN];
        while (fgets(line, MAX_LINE_LEN, files[i].fp)!= NULL) {
            int line_len = strlen(line);
            if (line_len > longest_line_len) {
                strcpy(longest_line, line);
                longest_line_len = line_len;
            }
        }
    }

    printf("Longest line found:\n%s\n", longest_line);

    for (int i = 0; i < num_files; i++) {
        fclose(files[i].fp);
    }

    return 0;
}