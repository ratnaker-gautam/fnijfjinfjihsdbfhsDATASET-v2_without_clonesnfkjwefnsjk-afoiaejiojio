//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKEN_LENGTH 256

typedef struct JsonNode {
    char *key;
    char *value;
    struct JsonNode *next;
} JsonNode;

JsonNode *create_node(const char *key, const char *value) {
    JsonNode *node = (JsonNode *)malloc(sizeof(JsonNode));
    node->key = strdup(key);
    node->value = strdup(value);
    node->next = NULL;
    return node;
}

void append_node(JsonNode **head, const char *key, const char *value) {
    JsonNode *new_node = create_node(key, value);
    if (*head == NULL) {
        *head = new_node;
    } else {
        JsonNode *current = *head;
        while (current->next) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void free_list(JsonNode *head) {
    JsonNode *current = head;
    while (current) {
        JsonNode *temp = current;
        current = current->next;
        free(temp->key);
        free(temp->value);
        free(temp);
    }
}

void print_json(JsonNode *head) {
    printf("{\n");
    JsonNode *current = head;
    while (current) {
        printf("  \"%s\": \"%s\"", current->key, current->value);
        current = current->next;
        if (current) {
            printf(",\n");
        } else {
            printf("\n");
        }
    }
    printf("}\n");
}

char *trim_whitespace(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return str;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = 0;

    return str;
}

void parse_json(const char *json_str, JsonNode **head) {
    char key[MAX_TOKEN_LENGTH] = {0};
    char value[MAX_TOKEN_LENGTH] = {0};
    char *pos = (char *)json_str;
    
    while (*pos) {
        if (*pos == '"') {
            pos++;
            char *key_start = pos;
            while (*pos && *pos != '"') pos++;
            if (*pos) {
                strncpy(key, key_start, pos - key_start);
                key[pos - key_start] = '\0';
                pos += 2; // skip colon and whitespace
                if (*pos == '"') {
                    pos++;
                    char *value_start = pos;
                    while (*pos && *pos != '"') pos++;
                    if (*pos) {
                        strncpy(value, value_start, pos - value_start);
                        value[pos - value_start] = '\0';
                        append_node(head, trim_whitespace(key), trim_whitespace(value));
                    }
                    pos++; // skip closing quote
                }
            }
        }
        pos++;
    }
}

int main() {
    JsonNode *head = NULL;
    
    const char *json_input = "{\"name\": \"Sir Lancelot\", \"quest\": \"The Holy Grail\", \"age\": \"30\"}";
    
    printf("Hark! The JSON parser doth commence!\n\n");
    
    parse_json(json_input, &head);
    
    printf("Behold! The parsed JSON hath been revealed:\n");
    print_json(head);
    
    free_list(head);
    printf("Forsooth, the JSON has been laid to rest!\n");
    
    return 0;
}