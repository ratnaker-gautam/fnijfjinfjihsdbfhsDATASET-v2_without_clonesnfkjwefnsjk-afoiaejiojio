//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode
{
    char type;
    union
    {
        int number;
        double decimal;
        char *string;
        struct JsonNode *object;
        struct JsonNode *array;
    } data;
    struct JsonNode *next;
} JsonNode;

void parseJson(char *jsonStr)
{
    // Allocate memory for the JSON parser
    JsonNode *root = malloc(sizeof(JsonNode));
    root->type = 'o';
    root->data.object = NULL;
    root->next = NULL;

    // Parse the JSON string
    parseJsonRecursive(jsonStr, root);

    // Print the JSON data
    printJson(root);
}

void parseJsonRecursive(char *jsonString, JsonNode *node)
{
    // Allocate memory for a new JSON node
    JsonNode *newNode = malloc(sizeof(JsonNode));

    // Check if the JSON string ends with a closing brace
    if (jsonString[0] == '}' || jsonString[0] == ']')
    {
        node->next = NULL;
        return;
    }

    // Determine the JSON data type
    switch (jsonString[0])
    {
        case '"':
            newNode->type = 's';
            newNode->data.string = strdup(jsonString);
            break;
        case 'N':
            newNode->type = 'n';
            newNode->data.number = atoi(jsonString);
            break;
        case 'D':
            newNode->type = 'd';
            newNode->data.decimal = atof(jsonString);
            break;
        case '{':
            newNode->type = 'o';
            newNode->data.object = node;
            parseJsonRecursive(jsonString + 1, newNode);
            break;
        case '[':
            newNode->type = 'a';
            newNode->data.array = node;
            parseJsonRecursive(jsonString + 1, newNode);
            break;
    }

    // Add the new JSON node to the end of the previous node's list
    node->next = newNode;
}

void printJson(JsonNode *node)
{
    switch (node->type)
    {
        case 'o':
            printf("{");
            printJson(node->data.object);
            printf("}");
            break;
        case 'a':
            printf("[");
            printJson(node->data.array);
            printf("]");
            break;
        case 's':
            printf("\"%s\"", node->data.string);
            break;
        case 'n':
            printf("%d", node->data.number);
            break;
        case 'd':
            printf("%f", node->data.decimal);
            break;
    }
}

int main()
{
    char jsonStr[] = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
    parseJson(jsonStr);

    return 0;
}