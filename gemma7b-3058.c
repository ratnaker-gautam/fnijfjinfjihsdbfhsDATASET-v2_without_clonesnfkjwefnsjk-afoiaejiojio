//Gemma-7B DATASET v1.0 Category: File Encyptor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 10

typedef struct Node
{
    char key[MAX_KEY_LENGTH];
    struct Node* next;
} Node;

Node* insertKey(Node* head, char key[])
{
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->key, key);
    newNode->next = NULL;

    if (head == NULL)
    {
        head = newNode;
    }
    else
    {
        Node* current = head;
        Node* previous = NULL;

        while (current)
        {
            if (strcmp(newNode->key, current->key) < 0)
            {
                previous = current;
                current = current->next;
            }
            else
            {
                break;
            }
        }

        if (previous)
        {
            previous->next = newNode;
        }
        else
        {
            head = newNode;
        }
    }

    return head;
}

int main()
{
    Node* head = NULL;

    char message[] = "Secret message";
    insertKey(head, message);

    char key[] = "Secret key";
    insertKey(head, key);

    char encryptedMessage[200] = "";

    encryptMessage(head, message, key, encryptedMessage);

    printf("Encrypted message: %s", encryptedMessage);

    return 0;
}

void encryptMessage(Node* head, char* message, char* key, char* encryptedMessage)
{
    Node* current = head;

    while (current)
    {
        char* currentKey = current->key;

        for (int i = 0; currentKey[i] != '\0'; i++)
        {
            int offset = currentKey[i] - 'a' + 1;

            encryptedMessage[i] = (message[i] - 'a' + offset) % 26 + 'a';
        }
    }
}