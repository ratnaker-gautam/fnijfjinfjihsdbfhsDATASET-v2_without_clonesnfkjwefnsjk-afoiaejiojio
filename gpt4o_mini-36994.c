//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define JSON_BUFFER_SIZE 4096
#define MAX_JSON_OBJECTS 20

typedef struct {
    char key[128];
    char value[128];
} JsonKeyValue;

// Function declarations
void parse_json(const char *json_string, JsonKeyValue *json_objects, int *count);
void print_json(JsonKeyValue *json_objects, int count);

// Main program to read JSON and parse it
int main() {
    const char *json_string = "{\"name\": \"John\", \"age\": \"30\", \"city\": \"New York\"}";
    JsonKeyValue json_objects[MAX_JSON_OBJECTS];
    int count = 0;

    printf("Thank you for using our JSON Parser!\n\n");
    printf("Input JSON String: \n%s\n\n", json_string);

    // Parse the json string
    parse_json(json_string, json_objects, &count);

    // Print parsed JSON
    print_json(json_objects, count);

    return 0;
}

// Function to parse a JSON string into key-value pairs
void parse_json(const char *json_string, JsonKeyValue *json_objects, int *count) {
    const char *ptr = json_string;
    char key[128], value[128];
    int in_key = 0, in_value = 0;

    while (*ptr) {
        if (*ptr == '"') {
            ptr++;
            if (!in_key) {
                // Reading key
                sscanf(ptr, "%127[^\"]", key);
                in_key = 1;
                ptr += strlen(key);
                // Move ptr to colon
                while (*ptr && *ptr != ':') ptr++;
                if (*ptr == ':') ptr++;
            } else {
                // Reading value
                sscanf(ptr, "%127[^\"]", value);
                in_value = 1;
                ptr += strlen(value);
                // Prepare to store key-value pair
                strcpy(json_objects[*count].key, key);
                strcpy(json_objects[*count].value, value);
                (*count)++;
                in_key = 0;
            }
        }
        ptr++;
    }
}

// Function to print parsed key-value pairs
void print_json(JsonKeyValue *json_objects, int count) {
    printf("Parsed JSON Key-Value Pairs: \n");
    for (int i = 0; i < count; i++) {
        printf("  Key: %s, Value: %s\n", json_objects[i].key, json_objects[i].value);
    }
}