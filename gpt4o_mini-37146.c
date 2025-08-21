//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 1024

typedef struct {
    char key[128];
    char value[256];
} JsonPair;

typedef struct {
    JsonPair pairs[MAX_JSON_SIZE];
    size_t size;
} JsonObject;

void trim_whitespace(char *str) {
    char *end;

    // Trim leading space
    while (isspace((unsigned char)*str)) str++;

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    // Null terminate
    *(end + 1) = '\0';
}

int parse_json(const char *json_str, JsonObject *json_obj) {
    const char *ptr = json_str;
    json_obj->size = 0;

    while (*ptr) {
        if (*ptr == '"') {
            ptr++;
            char key[128] = {0};
            char value[256] = {0};

            // Read key
            sscanf(ptr, "%127[^\"]", key);
            ptr += strlen(key) + 1; // move past key and quote
            
            trim_whitespace((char *)ptr); // Trim whitespace
            
            if (*ptr++ != ':') {
                printf("Invalid JSON: Expected ':'\n");
                return -1;
            }

            trim_whitespace((char *)ptr); // Trim whitespace

            // Read value
            if (*ptr == '"') {
                ptr++;
                sscanf(ptr, "%255[^\"]", value);
                ptr += strlen(value) + 1; // move past value and quote
            } else {
                printf("Invalid JSON: Expected '\"' for value\n");
                return -1;
            }

            // Store in JsonObject
            strcpy(json_obj->pairs[json_obj->size].key, key);
            strcpy(json_obj->pairs[json_obj->size].value, value);
            json_obj->size++;

            // To the next character
            trim_whitespace((char *)ptr);
            if (*ptr == ',') {
                ptr++;
            } else if (*ptr == '}') {
                break; // End of object
            } else {
                printf("Invalid JSON: Expected ',' or '}'\n");
                return -1;
            }
        } else {
            ptr++;
        }
    }

    return 0;
}

void print_json_object(const JsonObject *json_obj) {
    printf("{\n");
    for (size_t i = 0; i < json_obj->size; i++) {
        printf("  \"%s\": \"%s\"%s\n", json_obj->pairs[i].key, 
               json_obj->pairs[i].value, 
               (i < json_obj->size - 1) ? "," : "");
    }
    printf("}\n");
}

int main() {
    const char *json_data = "{\"name\":\"John\", \"age\":\"30\", \"city\":\"New York\"}";

    JsonObject json_obj;

    printf("Parsing JSON...\n");
    if (parse_json(json_data, &json_obj) == 0) {
        printf("Parsed JSON successfully!\n");
        print_json_object(&json_obj);
    } else {
        printf("Failed to parse JSON!\n");
    }

    return 0;
}