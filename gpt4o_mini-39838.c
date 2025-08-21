//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 1024
#define MAX_KEY_SIZE 128
#define MAX_VALUE_SIZE 256

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} KeyValuePair;

void trim_whitespace(char *str) {
    char *end;

    // Trim leading whitespace
    while (isspace((unsigned char)*str)) str++;

    // Trim trailing whitespace
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    // Null terminate after the last non-space character
    *(end + 1) = '\0';
}

int parse_json(const char *json, KeyValuePair *kv_pairs, int max_pairs) {
    const char *p = json;
    int pair_count = 0;

    while (*p) {
        // Skip whitespace
        while (isspace(*p)) p++;

        // Check for the start of an object
        if (*p == '{') {
            p++;
            continue;
        }

        // Read the key
        if (*p == '"') {
            p++;
            char key_buffer[MAX_KEY_SIZE] = {0};
            char value_buffer[MAX_VALUE_SIZE] = {0};

            char *key_ptr = key_buffer;
            while (*p && *p != '"') {
                *key_ptr++ = *p++;
            }
            *key_ptr = '\0';

            // Skip over the closing quote
            if (*p == '"') p++;
            trim_whitespace(p);

            // Expect a colon
            if (*p == ':') {
                p++;
                trim_whitespace(p);

                // Read the value (assumed to be a string for simplicity)
                if (*p == '"') {
                    p++;
                    char *value_ptr = value_buffer;
                    while (*p && *p != '"') {
                        *value_ptr++ = *p++;
                    }
                    *value_ptr = '\0';
                    p++;
                }

                // Save the key-value pair
                if (pair_count < max_pairs) {
                    strncpy(kv_pairs[pair_count].key, key_buffer, MAX_KEY_SIZE - 1);
                    strncpy(kv_pairs[pair_count].value, value_buffer, MAX_VALUE_SIZE - 1);
                    pair_count++;
                }
            }
        }

        // Skip over commas and whitespace
        trim_whitespace(p);
        if (*p == ',') {
            p++;
        }
        trim_whitespace(p);
    }
    
    return pair_count;
}

int main() {
    const char *json = "{\"name\": \"Alice\", \"age\": \"30\", \"city\": \"Wonderland\"}";
    KeyValuePair kv_pairs[MAX_JSON_SIZE / (MAX_KEY_SIZE + MAX_VALUE_SIZE)];
    int num_pairs = parse_json(json, kv_pairs, sizeof(kv_pairs) / sizeof(kv_pairs[0]));

    printf("Parsed JSON:\n");
    for (int i = 0; i < num_pairs; i++) {
        printf("Key: '%s', Value: '%s'\n", kv_pairs[i].key, kv_pairs[i].value);
    }

    return 0;
}