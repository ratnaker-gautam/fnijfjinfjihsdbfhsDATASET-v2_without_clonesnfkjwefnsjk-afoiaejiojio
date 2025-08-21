//Gemma-7B DATASET v1.0 Category: File Synchronizer ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    // The mystery begins...

    // Step 1: Gather the suspects.
    char suspect_a[MAX_BUFFER_SIZE];
    char suspect_b[MAX_BUFFER_SIZE];
    char suspect_c[MAX_BUFFER_SIZE];

    // Step 2: Search for the stolen file.
    FILE* file_a = fopen("suspect_a.txt", "r");
    FILE* file_b = fopen("suspect_b.txt", "r");
    FILE* file_c = fopen("suspect_c.txt", "r");

    // Step 3: Compare the file contents.
    char file_content_a[MAX_BUFFER_SIZE];
    char file_content_b[MAX_BUFFER_SIZE];
    char file_content_c[MAX_BUFFER_SIZE];

    read(file_a, file_content_a, MAX_BUFFER_SIZE);
    read(file_b, file_content_b, MAX_BUFFER_SIZE);
    read(file_c, file_content_c, MAX_BUFFER_SIZE);

    if (strcmp(file_content_a, file_content_b) == 0)
    {
        printf("Suspect A and B are the culprits!\n");
    }
    else if (strcmp(file_content_a, file_content_c) == 0)
    {
        printf("Suspect A and C are the culprits!\n");
    }
    else if (strcmp(file_content_b, file_content_c) == 0)
    {
        printf("Suspect B and C are the culprits!\n");
    }
    else
    {
        printf("The mystery remains unsolved.\n");
    }

    // The case is closed...

    return 0;
}