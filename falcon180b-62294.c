//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_BOOK_TITLE_LENGTH 256
#define MAX_BOOK_AUTHOR_LENGTH 256
#define MAX_BOOK_CONTENT_LENGTH (1024 * 1024) // 1 MB

typedef struct {
    char title[MAX_BOOK_TITLE_LENGTH];
    char author[MAX_BOOK_AUTHOR_LENGTH];
    char content[MAX_BOOK_CONTENT_LENGTH];
    int content_length;
} EBook;

void read_ebook(EBook *ebook) {
    char line[MAX_LINE_LENGTH];
    char *p;
    int line_count = 0;

    while (fgets(line, sizeof(line), stdin)!= NULL) {
        if (line_count == 0) {
            // Read book title
            p = strchr(line, ':');
            if (p!= NULL) {
                strncpy(ebook->title, line, p - line);
                ebook->title[p - line] = '\0';
            }
        } else if (line_count == 1) {
            // Read book author
            p = strchr(line, ':');
            if (p!= NULL) {
                strncpy(ebook->author, line, p - line);
                ebook->author[p - line] = '\0';
            }
        } else {
            // Read book content
            strcat(ebook->content, line);
            ebook->content_length += strlen(line);
        }

        line_count++;
    }
}

void display_ebook(EBook *ebook) {
    printf("Title: %s\n", ebook->title);
    printf("Author: %s\n", ebook->author);
    printf("Content length: %d\n", ebook->content_length);
}

int main() {
    EBook ebook;
    read_ebook(&ebook);
    display_ebook(&ebook);

    return 0;
}