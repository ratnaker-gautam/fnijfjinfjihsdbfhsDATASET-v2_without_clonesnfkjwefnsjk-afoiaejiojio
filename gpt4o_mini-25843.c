//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 1024
#define MAX_NAME_LENGTH 100
#define MAX_VALUE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} JSONKeyValue;

typedef struct {
    JSONKeyValue pairs[MAX_JSON_SIZE];
    int count;
} JSONObject;

// Function prototypes
void trim_whitespace(char *str);
void parse_json(const char *json, JSONObject *obj);
void display_json(const JSONObject *obj);

int main() {
    const char *json_string =
        "{ \"name\": \"John Doe\", \"age\": \"30\", \"city\": \"New York\", \"hobbies\": [\"reading\", \"gaming\", \"hiking\"] }";

    JSONObject json_object;
    json_object.count = 0; // Initialize the count to zero

    printf("🌟 Parsing JSON: %s\n", json_string);
    
    parse_json(json_string, &json_object);
    display_json(&json_object);

    return 0;
}

// Function to remove leading and trailing whitespaces
void trim_whitespace(char *str) {
    char *end;
    while (isspace((unsigned char)*str)) str++;
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = '\0';
}

// Function to parse the JSON string
void parse_json(const char *json, JSONObject *obj) {
    const char *ptr = json;
    char key[MAX_NAME_LENGTH], value[MAX_VALUE_LENGTH];
    int isString = 0;

    while (*ptr) {
        if (*ptr == '\"') {
            if (isString) {
                // End of string, so we store key/value
                trim_whitespace(key);
                trim_whitespace(value);
                // Store the key-value pair
                strcpy(obj->pairs[obj->count].name, key);
                strcpy(obj->pairs[obj->count++].value, value);
                isString = 0; // Toggle off
                value[0] = '\0'; // Reset value
                ptr++; // Move past closing quote
            } else {
                if (value[0] == '\0') {
                    // Starting a key or value
                    if (strlen(key) == 0) {
                        strcpy(key, ptr + 1); // Store key
                    } else {
                        strcpy(value, ptr + 1); // Store value
                    }
                }
                isString = 1; // Toggle on
                ptr++; // Move past opening quote
            }
        } else if (*ptr == ':') {
            // Move to the value position
        } else if (*ptr == ',') {
            // End of the value, prepare for the next key
            if (strlen(key) > 0) {
                trim_whitespace(key);
                trim_whitespace(value);
                // Store the key-value pair
                strcpy(obj->pairs[obj->count].name, key);
                strcpy(obj->pairs[obj->count++].value, value);
                key[0] = '\0'; // Reset key
                value[0] = '\0'; // Reset value
            }
        } else if (!isspace(*ptr)) {
            // Any character that's not a space, quote, or colon
        }
        ptr++;
    }
}

// Function to display the parsed JSON
void display_json(const JSONObject *obj) {
    printf("🎊 Parsed JSON Key-Value Pairs:\n");
    for (int i = 0; i < obj->count; i++) {
        printf("  \"%s\": \"%s\"\n", obj->pairs[i].name, obj->pairs[i].value);
    }
    printf("🎉 All done! Happy coding! 🌈\n");
}