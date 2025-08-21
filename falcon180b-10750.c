//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *title;
    char *author;
    char *content;
} Ebook;

int read_ebook_file(const char *filename, Ebook *ebook) {
    FILE *fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error: Could not open ebook file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    Ebook temp_ebook;
    int in_content = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (in_content) {
            strcat(temp_ebook.content, line);
            strcat(temp_ebook.content, "\n");
        } else {
            if (strstr(line, "Title:")!= NULL) {
                char *title_start = strstr(line, ":") + 1;
                temp_ebook.title = malloc(strlen(title_start) + 1);
                strcpy(temp_ebook.title, title_start);
            } else if (strstr(line, "Author:")!= NULL) {
                char *author_start = strstr(line, ":") + 1;
                temp_ebook.author = malloc(strlen(author_start) + 1);
                strcpy(temp_ebook.author, author_start);
            }
        }

        if (strstr(line, "Content:")!= NULL) {
            in_content = 1;
        }
    }

    if (temp_ebook.title == NULL || temp_ebook.author == NULL || temp_ebook.content == NULL) {
        printf("Error: Ebook file is missing required information.\n");
        return 1;
    }

    *ebook = temp_ebook;

    fclose(fp);
    return 0;
}

void print_ebook_info(const Ebook *ebook) {
    printf("Title: %s\n", ebook->title);
    printf("Author: %s\n", ebook->author);
    printf("Content:\n%s", ebook->content);
}

int main() {
    Ebook ebook;

    if (read_ebook_file("example.ebook", &ebook)!= 0) {
        return 1;
    }

    print_ebook_info(&ebook);

    free(ebook.title);
    free(ebook.author);
    free(ebook.content);

    return 0;
}