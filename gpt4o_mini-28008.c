//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 1024
#define MAX_KEY_SIZE 128
#define MAX_VALUE_SIZE 256

typedef struct KeyValuePair {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
    struct KeyValuePair* next;
} KeyValuePair;

KeyValuePair* parse_json(const char* json);
void free_key_value_pairs(KeyValuePair* pairs);
void trim_whitespace(char* str);
void print_key_value_pairs(KeyValuePair* pairs);
void skip_whitespace(const char** json);

int main() {
    const char* json_input = "{ \"name\": \"John\", \"age\": 30, \"city\": \"New York\" }";
    KeyValuePair* pairs = parse_json(json_input);
    
    if (pairs) {
        print_key_value_pairs(pairs);
        free_key_value_pairs(pairs);
    } else {
        printf("Failed to parse JSON.\n");
    }

    return 0;
}

KeyValuePair* parse_json(const char* json) {
    KeyValuePair* head = NULL;
    KeyValuePair* tail = NULL;
    const char* ptr = json;

    skip_whitespace(&ptr);
    if (*ptr != '{') {
        return NULL; // Expecting '{' at the beginning
    }
    ptr++; // Move past '{'

    while (*ptr) {
        skip_whitespace(&ptr);
        if (*ptr == '}') {
            break; // End of JSON object
        }

        KeyValuePair* pair = (KeyValuePair*)malloc(sizeof(KeyValuePair));
        if (!pair) {
            free_key_value_pairs(head); // Cleanup on memory allocation failure
            return NULL;
        }

        // Parse key
        if (*ptr != '"') {
            free(pair);
            free_key_value_pairs(head);
            return NULL;
        }
        ptr++; // Skip opening quote
        const char* key_start = ptr;
        while (*ptr && *ptr != '"') ptr++;
        int key_length = ptr - key_start;
        strncpy(pair->key, key_start, key_length);
        pair->key[key_length] = '\0'; // Null-terminate
        ptr++; // Skip closing quote

        skip_whitespace(&ptr);
        if (*ptr != ':') {
            free(pair);
            free_key_value_pairs(head);
            return NULL;
        }
        ptr++; // Skip ':'

        skip_whitespace(&ptr);
        // Parse value
        if (*ptr == '"') {
            ptr++; // Skip opening quote
            const char* value_start = ptr;
            while (*ptr && *ptr != '"') ptr++;
            int value_length = ptr - value_start;
            strncpy(pair->value, value_start, value_length);
            pair->value[value_length] = '\0'; // Null-terminate
            ptr++; // Skip closing quote
        } else if (isdigit(*ptr) || *ptr == '-') {
            const char* value_start = ptr;
            while (isdigit(*ptr) || *ptr == '-' || *ptr == '+') ptr++;
            int value_length = ptr - value_start;
            strncpy(pair->value, value_start, value_length);
            pair->value[value_length] = '\0'; // Null-terminate
        } else {
            free(pair);
            free_key_value_pairs(head);
            return NULL;
        }

        // Add to linked list
        pair->next = NULL;
        if (tail) {
            tail->next = pair;
        } else {
            head = pair;
        }
        tail = pair;

        skip_whitespace(&ptr);
        if (*ptr == ',') {
            ptr++; // Skip comma
        } else if (*ptr != '}') {
            free_key_value_pairs(head);
            return NULL;
        }
    }
    return head;
}

void free_key_value_pairs(KeyValuePair* pairs) {
    KeyValuePair* temp;
    while (pairs) {
        temp = pairs;
        pairs = pairs->next;
        free(temp);
    }
}

void print_key_value_pairs(KeyValuePair* pairs) {
    while (pairs) {
        printf("%s: %s\n", pairs->key, pairs->value);
        pairs = pairs->next;
    }
}

void trim_whitespace(char* str) {
    char* end;

    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    
    *(end + 1) = 0;
}

void skip_whitespace(const char** json) {
    while (isspace(**json)) (*json)++;
}