//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A JSON parser that's so good, it'll make you laugh out loud!

// Define the JSON types
typedef enum {
    JSON_NULL,
    JSON_BOOLEAN,
    JSON_NUMBER,
    JSON_STRING,
    JSON_ARRAY,
    JSON_OBJECT
} JSONType;

// Define the JSON object
typedef struct {
    JSONType type;
    union {
        int boolean;
        double number;
        char *string;
        struct {
            size_t size;
            void **elements;
        } array;
        struct {
            size_t size;
            char **keys;
            void **values;
        } object;
    } value;
} JSON;

// Parse a JSON string
JSON *parse_json(char *json) {
    // Allocate memory for the JSON object
    JSON *obj = malloc(sizeof(JSON));

    // Check if the JSON string is valid
    if (json == NULL || *json == '\0') {
        obj->type = JSON_NULL;
        return obj;
    }

    // Find the type of the JSON object
    switch (*json) {
        case 'n':
            obj->type = JSON_NULL;
            break;
        case 't':
        case 'f':
            obj->type = JSON_BOOLEAN;
            break;
        case '"':
            obj->type = JSON_STRING;
            break;
        case '[':
            obj->type = JSON_ARRAY;
            break;
        case '{':
            obj->type = JSON_OBJECT;
            break;
        default:
            obj->type = JSON_NUMBER;
    }

    // Parse the JSON value
    switch (obj->type) {
        case JSON_NULL:
            break;
        case JSON_BOOLEAN:
            obj->value.boolean = (*json == 't');
            break;
        case JSON_NUMBER:
            obj->value.number = strtod(json, NULL);
            break;
        case JSON_STRING: {
            // Allocate memory for the string
            size_t len = strlen(json);
            obj->value.string = malloc(len + 1);

            // Copy the string
            strncpy(obj->value.string, json + 1, len - 1);
            obj->value.string[len - 1] = '\0';
            break;
        }
        case JSON_ARRAY: {
            // Allocate memory for the array
            obj->value.array.size = 0;
            obj->value.array.elements = NULL;

            // Parse the array elements
            char *next = json + 1;
            while (*next != ']') {
                // Parse the next element
                JSON *element = parse_json(next);

                // Add the element to the array
                obj->value.array.size++;
                obj->value.array.elements = realloc(obj->value.array.elements, obj->value.array.size * sizeof(void *));
                obj->value.array.elements[obj->value.array.size - 1] = element;

                // Move to the next element
                next = strchr(next, ',') + 1;
            }

            break;
        }
        case JSON_OBJECT: {
            // Allocate memory for the object
            obj->value.object.size = 0;
            obj->value.object.keys = NULL;
            obj->value.object.values = NULL;

            // Parse the object members
            char *next = json + 1;
            while (*next != '}') {
                // Parse the next member
                char *key = next;
                next = strchr(next, ':') + 1;
                JSON *value = parse_json(next);

                // Add the member to the object
                obj->value.object.size++;
                obj->value.object.keys = realloc(obj->value.object.keys, obj->value.object.size * sizeof(char *));
                obj->value.object.keys[obj->value.object.size - 1] = malloc(strlen(key) + 1);
                strcpy(obj->value.object.keys[obj->value.object.size - 1], key);
                obj->value.object.values = realloc(obj->value.object.values, obj->value.object.size * sizeof(void *));
                obj->value.object.values[obj->value.object.size - 1] = value;

                // Move to the next member
                next = strchr(next, ',') + 1;
            }

            break;
        }
    }

    // Return the JSON object
    return obj;
}

// Print the JSON object
void print_json(JSON *obj, int indent) {
    // Print the indentation
    for (int i = 0; i < indent; i++) {
        printf("    ");
    }

    // Print the JSON value
    switch (obj->type) {
        case JSON_NULL:
            printf("null");
            break;
        case JSON_BOOLEAN:
            printf("%s", obj->value.boolean ? "true" : "false");
            break;
        case JSON_NUMBER:
            printf("%f", obj->value.number);
            break;
        case JSON_STRING:
            printf("\"%s\"", obj->value.string);
            break;
        case JSON_ARRAY:
            printf("[");
            for (size_t i = 0; i < obj->value.array.size; i++) {
                if (i > 0) {
                    printf(", ");
                }
                print_json(obj->value.array.elements[i], indent + 1);
            }
            printf("]");
            break;
        case JSON_OBJECT:
            printf("{");
            for (size_t i = 0; i < obj->value.object.size; i++) {
                if (i > 0) {
                    printf(", ");
                }
                printf("\"%s\": ", obj->value.object.keys[i]);
                print_json(obj->value.object.values[i], indent + 1);
            }
            printf("}");
            break;
    }

    // Print a newline
    printf("\n");
}

// Free the JSON object
void free_json(JSON *obj) {
    // Free the JSON value
    switch (obj->type) {
        case JSON_NULL:
            break;
        case JSON_BOOLEAN:
            break;
        case JSON_NUMBER:
            break;
        case JSON_STRING:
            free(obj->value.string);
            break;
        case JSON_ARRAY:
            for (size_t i = 0; i < obj->value.array.size; i++) {
                free_json(obj->value.array.elements[i]);
            }
            free(obj->value.array.elements);
            break;
        case JSON_OBJECT:
            for (size_t i = 0; i < obj->value.object.size; i++) {
                free(obj->value.object.keys[i]);
                free_json(obj->value.object.values[i]);
            }
            free(obj->value.object.keys);
            free(obj->value.object.values);
            break;
    }

    // Free the JSON object
    free(obj);
}

// The main function
int main(int argc, char **argv) {
    // Check if the user specified a JSON file
    if (argc != 2) {
        printf("Usage: %s <json_file>\n", argv[0]);
        return 1;
    }

    // Read the JSON file
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening JSON file");
        return 1;
    }

    // Get the size of the JSON file
    fseek(fp, 0, SEEK_END);
    size_t size = ftell(fp);
    rewind(fp);

    // Allocate memory for the JSON string
    char *json = malloc(size + 1);

    // Read the JSON string
    fread(json, size, 1, fp);
    fclose(fp);

    // Parse the JSON string
    JSON *obj = parse_json(json);

    // Print the JSON object
    print_json(obj, 0);

    // Free the JSON object
    free_json(obj);

    // Free the JSON string
    free(json);

    return 0;
}