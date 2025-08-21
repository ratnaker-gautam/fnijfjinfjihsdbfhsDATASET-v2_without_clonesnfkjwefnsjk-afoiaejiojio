//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_BUFFER_SIZE 1024

void strip_comments(char *source)
{
    char *comment_start = strstr(source, "//");
    if (comment_start)
    {
        char *comment_end = strstr(comment_start, "\n");
        if (comment_end)
        {
            memcpy(comment_start, comment_end, comment_end - comment_start);
        }
    }
}

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    FILE *fp;

    // Open the source file
    fp = fopen("source.c", "r");
    if (!fp)
    {
        perror("Error opening file");
        exit(1);
    }

    // Read the file contents
    size_t read_size = read(fp, buffer, MAX_BUFFER_SIZE);
    if (read_size == -1)
    {
        perror("Error reading file");
        exit(1);
    }

    // Strip comments
    strip_comments(buffer);

    // Print the beautified code
    printf("%s", buffer);

    fclose(fp);

    return 0;
}