//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 256
#define MAX_VALUE_LENGTH 256
#define BUFFER_SIZE 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValue;

void trim_whitespace(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return; 
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = 0;
}

int parse_json(const char *json, KeyValue *kv_pairs, int max_pairs) {
    int count = 0;
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];

    const char *p = json;
    while (*p && count < max_pairs) {
        // Skip whitespace and expect key
        while (*p && isspace(*p)) p++;

        if (*p != '"') break; 
        p++; // skip opening quote

        char *key_ptr = key;
        while (*p && *p != '"') {
            *key_ptr++ = *p++;
        }
        *key_ptr = '\0';
        trim_whitespace(key);
        
        if (*p++ != ':') break; // Skip colon
        
        while (*p && isspace(*p)) p++; // skip whitespace
        
        if (*p == '"') {
            p++; // skip opening quote

            char *value_ptr = value;
            while (*p && *p != '"') {
                *value_ptr++ = *p++;
            }
            *value_ptr = '\0';
            p++; // skip closing quote
        } else {
            char *value_ptr = value;
            while (*p && *p != ',' && *p != '}') {
                *value_ptr++ = *p++;
            }
            *value_ptr = '\0';
        }

        trim_whitespace(value);

        strncpy(kv_pairs[count].key, key, MAX_KEY_LENGTH);
        strncpy(kv_pairs[count].value, value, MAX_VALUE_LENGTH);
        count++;

        // Skip comma
        while (*p && (*p == ',' || isspace(*p))) p++;
    }
    return count;
}

void print_kv_pairs(KeyValue *kv_pairs, int count) {
    for (int i = 0; i < count; i++) {
        printf("Key: %s, Value: %s\n", kv_pairs[i].key, kv_pairs[i].value);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <json_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    char buffer[BUFFER_SIZE];
    fread(buffer, sizeof(char), BUFFER_SIZE - 1, file);
    buffer[BUFFER_SIZE - 1] = '\0'; // Null-terminate buffer
    fclose(file);

    KeyValue kv_pairs[10]; // Let's limit to 10 pairs for simplicity
    int count = parse_json(buffer, kv_pairs, 10);

    print_kv_pairs(kv_pairs, count);

    return EXIT_SUCCESS;
}