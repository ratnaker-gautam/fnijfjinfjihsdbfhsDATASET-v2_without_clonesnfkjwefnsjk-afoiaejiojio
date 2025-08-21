//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
    char type;
    union {
        int integerValue;
        double doubleValue;
        char* stringValue;
        struct JsonNode* arrayNode;
        struct JsonNode* objectNode;
    } data;
    struct JsonNode* next;
} JsonNode;

void parseJson(char* jsonStr) {
    JsonNode* head = NULL;
    JsonNode* tail = NULL;
    int i = 0;
    char* currentKey = NULL;
    char* currentValue = NULL;

    while (i < strlen(jsonStr)) {
        switch (jsonStr[i]) {
            case '{' :
                tail = malloc(sizeof(JsonNode));
                tail->type = 'o';
                tail->data.objectNode = NULL;
                tail->next = NULL;
                if (head == NULL) {
                    head = tail;
                } else {
                    tail->next = head;
                    head = tail;
                }
                break;
            case '}' :
                tail = head;
                while (tail->next) {
                    tail = tail->next;
                }
                free(tail);
                break;
            case '[' :
                tail = malloc(sizeof(JsonNode));
                tail->type = 'a';
                tail->data.arrayNode = NULL;
                tail->next = NULL;
                if (head == NULL) {
                    head = tail;
                } else {
                    tail->next = head;
                    head = tail;
                }
                break;
            case ']' :
                tail = head;
                while (tail->next) {
                    tail = tail->next;
                }
                free(tail);
                break;
            case '"':
                currentValue = malloc(MAX_BUFFER_SIZE);
                i++;
                while (jsonStr[i] != '"') {
                    currentValue[i - 1] = jsonStr[i];
                    i++;
                }
                currentValue[i - 1] = '\0';
                tail = head;
                while (tail->next) {
                    tail = tail->next;
                }
                tail->data.stringValue = currentValue;
                break;
            case ',':
                tail = head;
                while (tail->next) {
                    tail = tail->next;
                }
                free(tail);
                break;
            case ':':
                currentKey = malloc(MAX_BUFFER_SIZE);
                i++;
                while (jsonStr[i] != ':') {
                    currentKey[i - 1] = jsonStr[i];
                    i++;
                }
                currentKey[i - 1] = '\0';
                tail = head;
                while (tail->next) {
                    tail = tail->next;
                }
                tail->data.stringValue = currentKey;
                break;
            default:
                break;
        }
        i++;
    }
    printf("JSON data parsed successfully!\n");
}

int main() {
    char jsonStr[] = "{ 'name': 'John Doe', 'age': 30, 'interests': [ 'music', 'reading', 'coding' ] }";
    parseJson(jsonStr);
    return 0;
}