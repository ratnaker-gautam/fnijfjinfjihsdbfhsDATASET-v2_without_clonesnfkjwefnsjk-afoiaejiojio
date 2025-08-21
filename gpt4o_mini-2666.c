//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 256
#define MAX_VALUE_LENGTH 256

typedef struct KeyValue {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    struct KeyValue *next;
} KeyValue;

KeyValue* create_key_value(const char* key, const char* value) {
    KeyValue *kv = malloc(sizeof(KeyValue));
    if (kv == NULL) {
        perror("Failed to allocate memory for KeyValue");
        exit(EXIT_FAILURE);
    }
    strncpy(kv->key, key, MAX_KEY_LENGTH);
    strncpy(kv->value, value, MAX_VALUE_LENGTH);
    kv->next = NULL;
    return kv;
}

void free_key_values(KeyValue *head) {
    KeyValue *current = head;
    while (current != NULL) {
        KeyValue *next = current->next;
        free(current);
        current = next;
    }
}

void print_key_values(KeyValue *head) {
    KeyValue *current = head;
    while (current != NULL) {
        printf("%s: %s\n", current->key, current->value);
        current = current->next;
    }
}

char* trim_whitespace(char* str) {
    char *end;

    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return str;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = 0;

    return str;
}

void parse_json(const char *json_str, KeyValue **head) {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    int in_key = 1, in_quotes = 0;

    const char *p = json_str;
    while (*p) {
        if (*p == '\"') {
            in_quotes = !in_quotes;
            p++;
            continue;
        }
        if (in_quotes) {
            if (in_key) {
                char *k = key;
                while (*p && *p != '\"') {
                    *k++ = *p++;
                }
                *k = '\0';
                p++;
                in_key = 0;
            } else {
                char *v = value;
                while (*p && *p != '\"') {
                    *v++ = *p++;
                }
                *v = '\0';
                *head = create_key_value(trim_whitespace(key), trim_whitespace(value));
                head = &((*head)->next);
                p++;
                in_key = 1;
            }
        } else {
            p++;
        }
    }
}

int main() {
    // Example JSON string (a simple object)
    const char *json_str = "{\"name\": \"John Doe\", \"age\": \"30\", \"city\": \"New York\"}";
    KeyValue *head = NULL;

    parse_json(json_str, &head);
    print_key_values(head);

    free_key_values(head);
    return 0;
}