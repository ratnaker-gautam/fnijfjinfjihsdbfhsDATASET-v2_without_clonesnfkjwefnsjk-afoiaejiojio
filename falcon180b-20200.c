//Falcon-180B DATASET v1.0 Category: Building a JSON Parser ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure for JSON object
typedef struct json_object {
    char* key;
    char* value;
    struct json_object* next;
} JsonObject;

// Function to create new JSON object
JsonObject* create_object(char* key, char* value) {
    JsonObject* obj = (JsonObject*)malloc(sizeof(JsonObject));
    obj->key = key;
    obj->value = value;
    obj->next = NULL;
    return obj;
}

// Function to parse JSON string and return JSON object
JsonObject* parse_json(char* json_str) {
    JsonObject* root = NULL;
    char* token = strtok(json_str, "{}[],:");

    while(token!= NULL) {
        if(*token == '{') {
            char* key = strtok(NULL, "{},:");
            char* value = strtok(NULL, "{},:");

            JsonObject* obj = create_object(key, value);
            if(root == NULL) {
                root = obj;
            } else {
                JsonObject* curr = root;
                while(curr->next!= NULL) {
                    curr = curr->next;
                }
                curr->next = obj;
            }
        } else if(*token == '[') {
            char* value = strtok(NULL, "[]");

            JsonObject* obj = create_object(value, "");
            if(root == NULL) {
                root = obj;
            } else {
                JsonObject* curr = root;
                while(curr->next!= NULL) {
                    curr = curr->next;
                }
                curr->next = obj;
            }
        }

        token = strtok(NULL, "{}[],:");
    }

    return root;
}

// Function to print JSON object
void print_object(JsonObject* obj) {
    while(obj!= NULL) {
        printf("%s:%s\n", obj->key, obj->value);
        obj = obj->next;
    }
}

// Main function
int main() {
    char* json_str = "{\"name\":\"John\",\"age\":30,\"city\":\"New York\"}";
    JsonObject* root = parse_json(json_str);
    print_object(root);

    return 0;
}