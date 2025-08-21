//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A simple JSON parser in C

typedef struct JSON_Node {
    char *key;
    char *value;
    struct JSON_Node *next;
} JSON_Node;

JSON_Node *create_node(char *key, char *value) {
    JSON_Node *node = (JSON_Node*)malloc(sizeof(JSON_Node));
    node->key = key;
    node->value = value;
    node->next = NULL;
    return node;
}

int main() {
    char json[] = "{\"name\":\"John\",\"age\":30,\"city\":\"New York\"}";
    char *key, *value;
    JSON_Node *head = NULL;
    int i = 0;

    // Parse the JSON string
    while (json[i]!= '\0') {
        if (json[i] == '\"' && json[i+1] == '\"') {
            key = &json[i+2];
            i += 3;
        } else if (json[i] == '\"' && json[i+1] == ':') {
            value = &json[i+2];
            i += 4;
        } else if (json[i] == ',') {
            i++;
        } else if (json[i] == '}') {
            break;
        } else if (json[i] == '\"') {
            head = create_node(key, value);
            head->next = NULL;
            head = head->next;
        }
    }

    // Print the JSON object
    printf("{\"name\":%s,\"age\":%d,\"city\":%s}\n", head->key, atoi(head->value), head->next? head->next->key : NULL);

    return 0;
}