//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct JsonNode {
    char *key;
    char *value;
    struct JsonNode *next;
} JsonNode;

JsonNode *createNode(char *key, char *value) {
    JsonNode *node = (JsonNode *)malloc(sizeof(JsonNode));
    node->key = strdup(key);
    node->value = strdup(value);
    node->next = NULL;
    return node;
}

void freeNode(JsonNode *node) {
    if (node) {
        free(node->key);
        free(node->value);
        free(node);
    }
}

void freeList(JsonNode *head) {
    JsonNode *current = head;
    JsonNode *next;
    while (current != NULL) {
        next = current->next;
        freeNode(current);
        current = next;
    }
}

char *trimWhitespace(char *str) {
    while (isspace(*str)) str++; // Left trim
    char *end = str + strlen(str) - 1;
    while (end > str && isspace(*end)) end--; // Right trim
    *(end + 1) = '\0'; // Null-terminate the string
    return str;
}

JsonNode *parseJson(const char *json) {
    JsonNode *head = NULL;
    JsonNode *tail = NULL;

    char *temp = strdup(json);
    char *line = strtok(temp, "\n");

    while (line) {
        line = trimWhitespace(line);
        if (line[0] == '{' || line[0] == '}') {
            line = strtok(NULL, "\n");
            continue; // Skip the curly braces
        }

        char *key = strtok(line, ":");
        char *value = strtok(NULL, ":");

        if (key && value) {
            key = trimWhitespace(key);
            value = trimWhitespace(value);
            value = trimWhitespace(value + 1); // Skip initial quote
            
            if (value[strlen(value) - 1] == ',') {
                value[strlen(value) - 1] = '\0'; // Remove trailing comma
            }
            if (value[strlen(value) - 1] == '"') {
                value[strlen(value) - 1] = '\0'; // Remove trailing quote
            }
            
            JsonNode *node = createNode(key, value);
            if (!head) {
                head = node;
                tail = node;
            } else {
                tail->next = node;
                tail = node;
            }
        }
        line = strtok(NULL, "\n");
    }

    free(temp);
    return head;
}

void printJson(JsonNode *head) {
    JsonNode *current = head;
    while (current != NULL) {
        printf("Key: %s, Value: %s\n", current->key, current->value);
        current = current->next;
    }
}

int main() {
    const char *json_data = "{\n"
                            "    \"name\": \"John Doe\",\n"
                            "    \"age\": \"30\",\n"
                            "    \"city\": \"New York\",\n"
                            "    \"is_student\": \"false\"\n"
                            "}\n";

    JsonNode *jsonList = parseJson(json_data);
    printJson(jsonList);
    freeList(jsonList);

    return 0;
}