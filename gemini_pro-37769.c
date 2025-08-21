//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct node
{
    char ch;
    struct node *next;
} node;

node *head = NULL;

void insert(char ch)
{
    node *new_node = (node *)malloc(sizeof(node));
    new_node->ch = ch;
    new_node->next = head;
    head = new_node;
}

void print_list()
{
    node *current = head;
    while (current != NULL)
    {
        printf("%c", current->ch);
        current = current->next;
    }
    printf("\n");
}

void free_list()
{
    while (head != NULL)
    {
        node *next = head->next;
        free(head);
        head = next;
    }
}

int main()
{
    char str[] = "Hello, world!";
    for (int i = 0; i < strlen(str); i++)
    {
        insert(str[i]);
    }

    print_list();
    free_list();

    return 0;
}