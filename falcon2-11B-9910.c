//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 1024

typedef struct {
    char* key;
    char* value;
} JSON_NODE;

JSON_NODE parse_json(const char* json) {
    JSON_NODE node;
    char* key = NULL;
    char* value = NULL;
    int length = strlen(json);
    
    node.key = strdup(json);
    node.value = NULL;
    
    while (length > 0) {
        char c = json[0];
        if (isalnum(c)) {
            if (key == NULL) {
                key = strdup(&json[0]);
                length--;
            } else {
                value = strdup(&json[0]);
                length--;
            }
        } else if (c == ':') {
            if (key == NULL) {
                node.key = key;
                node.value = value;
                return node;
            } else {
                node.key = key;
                key = NULL;
                value = NULL;
            }
        } else if (c == ',') {
            if (key == NULL) {
                node.key = key;
                node.value = value;
                return node;
            } else {
                node.key = key;
                key = NULL;
                value = NULL;
            }
        } else if (c == '}') {
            node.key = key;
            node.value = value;
            return node;
        }
        json++;
        length--;
    }
    
    return node;
}

int main() {
    const char* json = "{\"name\":\"John\",\"age\":30,\"city\":\"New York\"}";
    JSON_NODE node = parse_json(json);
    
    printf("Name: %s\n", node.key);
    printf("Value: %s\n", node.value);
    
    return 0;
}