//Gemma-7B DATASET v1.0 Category: File Backup System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 255

typedef struct FileEntry
{
    char filename[MAX_FILE_NAME_LENGTH];
    struct FileEntry* next;
} FileEntry;

int main()
{
    FileEntry* head = NULL;
    char filename[MAX_FILE_NAME_LENGTH];

    // Insert file entries
    printf("Enter filename: ");
    scanf("%s", filename);
    InsertFileEntry(&head, filename);

    printf("Enter filename: ");
    scanf("%s", filename);
    InsertFileEntry(&head, filename);

    // List file entries
    ListFileEntries(head);

    // Search file entries
    printf("Enter filename to search: ");
    scanf("%s", filename);
    SearchFileEntries(head, filename);

    // Delete file entries
    printf("Enter filename to delete: ");
    scanf("%s", filename);
    DeleteFileEntry(&head, filename);

    return 0;
}

void InsertFileEntry(FileEntry** head, char* filename)
{
    FileEntry* newEntry = malloc(sizeof(FileEntry));
    newEntry->next = NULL;
    strcpy(newEntry->filename, filename);

    if (*head == NULL)
    {
        *head = newEntry;
    }
    else
    {
        (*head)->next = newEntry;
        *head = newEntry;
    }
}

void ListFileEntries(FileEntry* head)
{
    while (head)
    {
        printf("%s\n", head->filename);
        head = head->next;
    }
}

void SearchFileEntries(FileEntry* head, char* filename)
{
    while (head)
    {
        if (strcmp(head->filename, filename) == 0)
        {
            printf("File found: %s\n", head->filename);
            return;
        }
        head = head->next;
    }

    printf("File not found: %s\n", filename);
}

void DeleteFileEntry(FileEntry** head, char* filename)
{
    FileEntry* previous = NULL;
    FileEntry* current = *head;

    while (current)
    {
        if (strcmp(current->filename, filename) == 0)
        {
            if (previous)
            {
                previous->next = current->next;
            }
            else
            {
                *head = current->next;
            }

            free(current);
            return;
        }

        previous = current;
        current = current->next;
    }

    printf("File not found: %s\n", filename);
}