//Gemma-7B DATASET v1.0 Category: Ebook reader ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void introspective_ebook_reader(char *filename)
{
    FILE *fp;
    char line[1024];
    int line_number = 1;
    char *book_title = NULL;
    char *author_name = NULL;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    // Read the book title and author name
    while (fgets(line, 1024, fp) != NULL)
    {
        // Extract the book title and author name
        if (strstr(line, "Book Title:") != NULL)
        {
            book_title = strdup(strtok(line, ":"));
        }
        if (strstr(line, "Author:") != NULL)
        {
            author_name = strdup(strtok(line, ":"));
        }
    }

    // Print the book title and author name
    if (book_title && author_name)
    {
        printf("Book Title: %s\n", book_title);
        printf("Author Name: %s\n", author_name);
    }
    else
    {
        printf("Error extracting book title and author name.\n");
    }

    fclose(fp);
}

int main()
{
    introspective_ebook_reader("my_book.txt");
    return 0;
}