//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct JsonNode {
    char type;
    union {
        int number;
        double decimal;
        char *string;
        struct JsonNode *object;
        struct JsonNode *array;
    } data;
    struct JsonNode *next;
} JsonNode;

JsonNode *parseJson(char *jsonStr) {
    JsonNode *head = NULL;
    JsonNode *tail = NULL;

    // Allocate memory for the root node
    head = malloc(sizeof(JsonNode));
    tail = head;

    // Parse the JSON string
    parseJsonRecursive(jsonStr, head, tail);

    return head;
}

void parseJsonRecursive(char *jsonStr, JsonNode *head, JsonNode *tail) {
    // Check if the JSON string ends with a closing brace
    if (jsonStr[0] == '}' || jsonStr[0] == ']') {
        tail->next = NULL;
        return;
    }

    // Determine the type of the JSON value
    switch (jsonStr[0]) {
        case '"':
            tail->type = 's';
            tail->data.string = strdup(jsonStr + 1);
            break;
        case 'n':
            tail->type = 'i';
            tail->data.number = atoi(jsonStr + 1);
            break;
        case 'r':
            tail->type = 'd';
            tail->data.decimal = atof(jsonStr + 1);
            break;
        case '{':
            tail->type = 'o';
            tail->data.object = parseJson(jsonStr + 1);
            break;
        case '[':
            tail->type = 'a';
            tail->data.array = parseJson(jsonStr + 1);
            break;
    }

    // Allocate memory for the next node
    tail->next = malloc(sizeof(JsonNode));
    tail = tail->next;

    // Continue parsing the JSON string
    parseJsonRecursive(jsonStr + 1, head, tail);
}

int main() {
    char *jsonStr = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
    JsonNode *head = parseJson(jsonStr);

    // Print the JSON data
    printf("Name: %s\n", head->data.object->data.string);
    printf("Age: %d\n", head->data.object->data.number);
    printf("Interests: ");
    for (JsonNode *node = head->data.object->data.array; node; node = node->next) {
        printf("%s, ", node->data.string);
    }

    return 0;
}