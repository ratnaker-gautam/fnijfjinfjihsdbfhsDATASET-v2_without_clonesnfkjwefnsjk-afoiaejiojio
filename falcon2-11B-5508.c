//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define JSON_ERROR_OCCURED -1
#define JSON_SUCCESS 0

// A struct to hold the JSON object
typedef struct json_object {
    char *key;
    char *value;
} json_object;

// A function to read and parse the JSON string
int parse_json(char *json, json_object **root) {
    char *ptr, *temp;
    json_object *current, *new_object, *parent;

    // Check for NULL pointer
    if (json == NULL || root == NULL) {
        return JSON_ERROR_OCCURED;
    }

    // Initialize current, parent and new_object variables
    current = parent = new_object = NULL;

    // Initialize the pointers
    ptr = temp = NULL;

    // Split the JSON string into key-value pairs
    while ((ptr = strstr(json, ","))!= NULL) {

        // Check if the pointer is pointing to the last character of the JSON string
        if (ptr == (json + strlen(json))) {
            break;
        }

        // Check if the current object is null
        if (current == NULL) {
            current = (json_object *)malloc(sizeof(json_object));
            if (current == NULL) {
                return JSON_ERROR_OCCURED;
            }
            strcpy(current->key, ptr);
            current->value = NULL;
        } else {
            new_object = (json_object *)malloc(sizeof(json_object));
            if (new_object == NULL) {
                return JSON_ERROR_OCCURED;
            }
            strcpy(new_object->key, ptr);
            new_object->value = NULL;
            parent->value = new_object;
            parent = new_object;
        }

        // Move the pointer to the next pair
        json = (json + strlen(ptr + 1)) + 1;

        // Get the value
        while ((temp = strchr(ptr + 1, ','))!= NULL) {
            *temp = '\0';
            strcpy(new_object->value, temp + 1);
            temp = (temp + 1) + strlen(temp + 1);
            json = (json + strlen(temp + 1)) + 1;
        }
    }

    // Check if the current object is null
    if (current == NULL) {
        return JSON_ERROR_OCCURED;
    }

    // Check if the parent object is null
    if (parent == NULL) {
        *root = current;
    } else {
        parent->value = current;
    }

    return JSON_SUCCESS;
}

// A function to print the JSON object
void print_json(json_object *root) {
    if (root == NULL) {
        return;
    }

    printf("[%s]: %s\n", root->key, root->value);
    print_json(root->value);
}

int main() {
    char json[] = "{ \"name\": \"John\", \"age\": 25, \"city\": \"New York\" }";
    json_object *root;
    int ret;

    ret = parse_json(json, &root);
    if (ret!= JSON_SUCCESS) {
        printf("JSON parsing failed: %d\n", ret);
        return 1;
    }

    print_json(root);
    return 0;
}