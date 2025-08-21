//Gemma-7B DATASET v1.0 Category: File handling ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAX_FILES 10

typedef struct File
{
    char name[256];
    int size;
    FILE* fp;
} File;

File files[MAX_FILES];

void initializeFiles()
{
    for(int i = 0; i < MAX_FILES; i++)
    {
        files[i].name[0] = '\0';
        files[i].size = 0;
        files[i].fp = NULL;
    }
}

void openFile(char* name, int size)
{
    for(int i = 0; i < MAX_FILES; i++)
    {
        if(files[i].name[0] == '\0')
        {
            strcpy(files[i].name, name);
            files[i].size = size;
            files[i].fp = fopen(name, "w");
            return;
        }
    }

    printf("Error: File limit reached.\n");
}

void closeFile(char* name)
{
    for(int i = 0; i < MAX_FILES; i++)
    {
        if(strcmp(files[i].name, name) == 0)
        {
            fclose(files[i].fp);
            files[i].name[0] = '\0';
            files[i].size = 0;
            files[i].fp = NULL;
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main()
{
    initializeFiles();

    openFile("test.txt", 1024);
    closeFile("test.txt");

    return 0;
}