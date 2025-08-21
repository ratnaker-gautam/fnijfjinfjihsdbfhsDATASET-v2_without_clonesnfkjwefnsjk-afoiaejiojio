//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: realistic
#include<stdio.h>
#include<string.h>
#include<stdlib.h>

struct List
{
    char name[20];
    struct List* next;
};

struct List* head = NULL;

void addToList(char* name)
{
    struct List* newNode = (struct List*)malloc(sizeof(struct List));
    if(newNode == NULL)
    {
        printf("Memory allocation error!\n");
        return;
    }
    strcpy(newNode->name, name);
    newNode->next = NULL;

    if(head == NULL)
    {
        head = newNode;
    }
    else
    {
        struct List* temp = head;
        while(temp->next!= NULL)
        {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void removeFromList(char* name)
{
    struct List* temp = head;
    struct List* prev = NULL;
    while(temp!= NULL)
    {
        if(strcmp(temp->name, name) == 0)
        {
            if(prev == NULL)
            {
                head = temp->next;
            }
            else
            {
                prev->next = temp->next;
            }
            free(temp);
            break;
        }
        prev = temp;
        temp = temp->next;
    }
}

void displayList()
{
    struct List* temp = head;
    while(temp!= NULL)
    {
        printf("%s\n", temp->name);
        temp = temp->next;
    }
}

int main()
{
    addToList("John");
    addToList("Jane");
    addToList("Mark");
    displayList();
    removeFromList("Jane");
    displayList();
    return 0;
}