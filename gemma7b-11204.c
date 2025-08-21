//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JSON_Node {
    char type;
    union {
        int number;
        double decimal;
        char *string;
        struct JSON_Node *object;
        struct JSON_Node *array;
    } data;
    struct JSON_Node *next;
} JSON_Node;

JSON_Node *parseJSON(char *jsonStr)
{
    JSON_Node *head = NULL;
    JSON_Node *currNode = NULL;
    int i = 0;
    int length = strlen(jsonStr);

    for (i = 0; i < length; i++)
    {
        switch (jsonStr[i])
        {
            case '"':
                if (currNode)
                {
                    currNode->data.string = malloc(MAX_BUFFER_SIZE);
                    strcpy(currNode->data.string, &jsonStr[i + 1]);
                    i++;
                    while (jsonStr[i] != '"')
                    {
                        i++;
                    }
                    currNode->next = malloc(sizeof(JSON_Node));
                    currNode = currNode->next;
                }
                else
                {
                    head = malloc(sizeof(JSON_Node));
                    currNode = head;
                    currNode->data.string = malloc(MAX_BUFFER_SIZE);
                    strcpy(currNode->data.string, &jsonStr[i + 1]);
                    i++;
                    while (jsonStr[i] != '"')
                    {
                        i++;
                    }
                }
                break;
            case ' ':
            case ',':
            case ':':
            case ']':
            case '}':
                if (currNode)
                {
                    currNode->next = malloc(sizeof(JSON_Node));
                    currNode = currNode->next;
                }
                break;
            default:
                if (currNode)
                {
                    currNode->data.number = jsonStr[i] - '0';
                }
                else
                {
                    head = malloc(sizeof(JSON_Node));
                    currNode = head;
                    currNode->data.number = jsonStr[i] - '0';
                }
                break;
        }
    }

    return head;
}

int main()
{
    char jsonStr[] = "{ 'name': 'John Doe', 'age': 30 }";
    JSON_Node *head = parseJSON(jsonStr);

    while (head)
    {
        switch (head->type)
        {
            case 'o':
                printf("Object:\n");
                break;
            case 'a':
                printf("Array:\n");
                break;
            case 's':
                printf("String: %s\n", head->data.string);
                break;
            case 'n':
                printf("Number: %d\n", head->data.number);
                break;
            case 'd':
                printf("Decimal: %f\n", head->data.decimal);
                break;
        }
        head = head->next;
    }

    return 0;
}