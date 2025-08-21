//Gemma-7B DATASET v1.0 Category: File Backup System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_BUFFER_SIZE 1024

typedef struct FileEntry
{
    char filename[256];
    int size;
    FILE* file;
} FileEntry;

FileEntry files[MAX_FILES];

void backup_file(char* filename)
{
    FILE* file = fopen(filename, "r");
    if (!file)
    {
        return;
    }

    FileEntry* file_entry = &files[0];

    for (int i = 0; i < MAX_FILES; i++)
    {
        if (!file_entry->file)
        {
            break;
        }

        if (strcmp(file_entry->filename, filename) == 0)
        {
            break;
        }

        file_entry++;
    }

    if (file_entry->file)
    {
        fclose(file);
        return;
    }

    file_entry->filename[0] = '\0';
    file_entry->size = 0;
    file_entry->file = file;

    fclose(file);
}

int main()
{
    backup_file("test.txt");
    backup_file("another.txt");
    backup_file("test.txt");

    for (int i = 0; i < MAX_FILES; i++)
    {
        if (files[i].file)
        {
            printf("%s\n", files[i].filename);
        }
    }

    return 0;
}