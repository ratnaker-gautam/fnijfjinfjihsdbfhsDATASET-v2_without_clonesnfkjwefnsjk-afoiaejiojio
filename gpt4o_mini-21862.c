//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 2048
#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 500

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} KeyValuePair;

void parse_json(const char *json, KeyValuePair *pairs, int *count) {
    const char *p = json;
    char current_key[MAX_KEY_SIZE];
    char current_value[MAX_VALUE_SIZE];
    int in_string = 0; // To toggle when inside string
    int key_length = 0;
    int value_length = 0;

    while (*p) {
        if (*p == '\"') {
            in_string = !in_string; // Toggle string state
            p++;
            continue;
        }

        if (in_string) {
            // If we are in a string, distinguish between key and value
            if (key_length > 0 && value_length == 0) {
                // Reading value
                current_value[value_length++] = *p;
            } else {
                // Reading key
                current_key[key_length++] = *p;
            }
        } else {
            // If not inside string, read other characters
            if (*p == ':') {
                current_key[key_length] = '\0'; // Null-terminate key
                key_length = 0; // Reset key length
                p++; // Move past `:`
                continue;
            }

            if (*p == ',') {
                current_value[value_length] = '\0'; // Null-terminate value
                // Store key-value pair in the array
                strcpy(pairs[*count].key, current_key);
                strcpy(pairs[*count].value, current_value);
                (*count)++;
                value_length = 0; // Reset value length
                key_length = 0; // Reset for next key
                p++; // Move past `,`
                continue;
            }
        }

        p++;
    }

    // Handle last key-value pair after the loop
    if (key_length > 0 && value_length > 0) {
        current_value[value_length] = '\0'; // Null-terminate last value
        strcpy(pairs[*count].key, current_key);
        strcpy(pairs[*count].value, current_value);
        (*count)++;
    }
}

void print_parsed_json(KeyValuePair *pairs, int count) {
    for (int i = 0; i < count; i++) {
        printf("Key: %s, Value: %s\n", pairs[i].key, pairs[i].value);
    }
}

int main() {
    const char *json_input = "{\"name\":\"John Doe\", \"age\":\"30\", \"city\":\"New York\"}";
    KeyValuePair pairs[MAX_JSON_SIZE / 2]; // Rough estimate for capacity
    int count = 0;

    parse_json(json_input, pairs, &count);
    print_parsed_json(pairs, count);

    return 0;
}