//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 1024
#define MAX_KEY_SIZE 128
#define MAX_VALUE_SIZE 512

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} KeyValuePair;

void trim(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    *(end + 1) = 0;
}

int parse_json(const char *json, KeyValuePair *pairs) {
    const char *ptr = json;
    int pair_count = 0;

    while (*ptr) {
        if (*ptr == '{' || *ptr == '}') {
            ptr++;
            continue;
        }

        if (*ptr == '"') {
            ptr++;
            char key[MAX_KEY_SIZE] = {0};
            char value[MAX_VALUE_SIZE] = {0};

            char *key_ptr = key;
            while (*ptr != '"' && pair_count < MAX_JSON_SIZE) {
                *key_ptr++ = *ptr++;
            }
            *key_ptr = '\0';
            ptr++; // Skip closing quote

            // Skip whitespace and colon
            while (isspace(*ptr) || *ptr == ':') ptr++;
            if (*ptr == '"') {
                ptr++;
                char *value_ptr = value;
                while (*ptr != '"' && pair_count < MAX_JSON_SIZE) {
                    *value_ptr++ = *ptr++;
                }
                *value_ptr = '\0';
                ptr++; // Skip closing quote

                // Store key-value pair
                strcpy(pairs[pair_count].key, key);
                strcpy(pairs[pair_count].value, value);
                pair_count++;
            }
        }
        ptr++;
    }
    return pair_count;
}

void print_pairs(KeyValuePair *pairs, int count) {
    printf("{\n");
    for (int i = 0; i < count; i++) {
        printf("  \"%s\": \"%s\"", pairs[i].key, pairs[i].value);
        if (i < count - 1) printf(",\n");
    }
    printf("\n}\n");
}

int main() {
    char json[MAX_JSON_SIZE];
    KeyValuePair pairs[MAX_JSON_SIZE / 2]; // estimation for pairs
    printf("Welcome to the JSON Inception Parser!\n");
    printf("Enter your JSON (max %d characters):\n", MAX_JSON_SIZE);

    // Read JSON into memory
    fgets(json, MAX_JSON_SIZE, stdin);
    trim(json);

    // Parse the JSON
    int count = parse_json(json, pairs);
    if (count > 0) {
        printf("\nExtracted Key-Value Pairs:\n");
        print_pairs(pairs, count);
    } else {
        printf("No valid key-value pairs found. Double-check your JSON syntax!\n");
    }

    return 0;
}