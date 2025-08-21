//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

typedef struct JsonNode
{
    char type;
    union
    {
        int number;
        double decimal;
        char* string;
        struct JsonNode* object;
        struct JsonNode* array;
    } data;
    struct JsonNode* next;
} JsonNode;

void parseJson(char* jsonStr)
{
    int i = 0;
    int length = strlen(jsonStr);
    JsonNode* head = NULL;
    JsonNode* tail = NULL;

    while (i < length)
    {
        switch (jsonStr[i])
        {
            case '"':
                tail = malloc(sizeof(JsonNode));
                tail->type = 's';
                tail->data.string = malloc(MAX_BUFFER_SIZE);
                memcpy(tail->data.string, &jsonStr[i + 1], MAX_BUFFER_SIZE - 1);
                tail->next = NULL;
                if (head)
                {
                    head->next = tail;
                }
                else
                {
                    head = tail;
                }
                break;
            case ' ':
            case ',':
            case ':':
            case ']':
            case '}':
                break;
            default:
                tail = malloc(sizeof(JsonNode));
                tail->type = 'n';
                tail->data.number = jsonStr[i] - '0';
                tail->next = NULL;
                if (head)
                {
                    head->next = tail;
                }
                else
                {
                    head = tail;
                }
                break;
        }
        i++;
    }

    // Print the JSON data
    for (head = head; head; head = head->next)
    {
        switch (head->type)
        {
            case 's':
                printf("String: %s\n", head->data.string);
                break;
            case 'n':
                printf("Number: %d\n", head->data.number);
                break;
        }
    }
}

int main()
{
    char* jsonStr = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
    parseJson(jsonStr);
    return 0;
}