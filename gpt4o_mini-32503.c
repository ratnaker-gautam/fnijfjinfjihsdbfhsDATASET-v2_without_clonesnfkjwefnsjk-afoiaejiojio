//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *key;
    char *value;
} JSON_KeyValue;

// Function Prototypes
void trim_whitespace(char *str);
int parse_json(const char *json_string, JSON_KeyValue **key_values);
void free_key_values(JSON_KeyValue *key_values, int count);

// Entry Point
int main() {
    const char *json_input = "{\"name\": \"John Doe\", \"age\": \"30\", \"city\": \"New York\"}";
    
    JSON_KeyValue *key_values = NULL;
    int count = parse_json(json_input, &key_values);
    
    if (count >= 0) {
        for (int i = 0; i < count; i++) {
            printf("Key: %s, Value: %s\n", key_values[i].key, key_values[i].value);
        }
    } else {
        fprintf(stderr, "Failed to parse JSON.\n");
    }
    
    free_key_values(key_values, count);
    return 0;
}

// Function to trim leading and trailing whitespaces
void trim_whitespace(char *str) {
    char *end;

    // Trim leading whitespace
    while (isspace((unsigned char)*str)) str++;

    // Trim trailing whitespace
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    
    end[1] = '\0';
}

// Function to parse JSON string
int parse_json(const char *json_string, JSON_KeyValue **key_values) {
    if (!json_string) return -1;

    *key_values = malloc(10 * sizeof(JSON_KeyValue)); // Initial capacity
    int index = 0;

    const char *ptr = json_string;
    while (*ptr) {
        if (*ptr == '{') { 
            ptr++; // Skip '{'
        }

        char key[256], value[256];
        char *key_ptr = key;
        char *value_ptr = value;

        // Parse Key
        while (*ptr && *ptr != ':') {
            if (*ptr == '"') {
                ptr++;
                while (*ptr && *ptr != '"') {
                    *key_ptr++ = *ptr++;
                }
                *key_ptr = '\0';
                trim_whitespace(key);
                ptr++; // Skip ':'
                break;
            }
            ptr++;
        }

        // Parse Value
        while (*ptr && *ptr != ',' && *ptr != '}') {
            if (*ptr == '"') {
                ptr++;
                while (*ptr && *ptr != '"') {
                    *value_ptr++ = *ptr++;
                }
                *value_ptr = '\0';
                trim_whitespace(value);
                ptr++; // Skip ',' or '}'
                break;
            }
            ptr++;
        }

        // Store the key-value pair
        (*key_values)[index].key = strdup(key);
        (*key_values)[index].value = strdup(value);
        index++;

        // Increase capacity if needed
        if (index % 10 == 0) {
            *key_values = realloc(*key_values, (index + 10) * sizeof(JSON_KeyValue));
        }
    }

    return index; // Return number of parsed key-value pairs
}

// Function to free allocated memory for key-value pairs
void free_key_values(JSON_KeyValue *key_values, int count) {
    for (int i = 0; i < count; i++) {
        free(key_values[i].key);
        free(key_values[i].value);
    }
    free(key_values);
}