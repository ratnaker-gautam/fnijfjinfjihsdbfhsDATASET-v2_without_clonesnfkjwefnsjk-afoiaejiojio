//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct JSONValue {
    char *key;
    char *value;
    struct JSONValue *next;
} JSONValue;

void trim_whitespace(char **str) {
    while (isspace(**str)) (*str)++;
    char *end = *str + strlen(*str) - 1;
    while (end > *str && isspace(*end)) end--;
    end[1] = '\0';
}

char *extract_key(char **str) {
    char *start = *str;
    while (**str && **str != ':') (*str)++;
    size_t len = *str - start;
    char *key = (char *)malloc(len + 1);
    strncpy(key, start, len);
    key[len] = '\0';
    (*str)++;
    trim_whitespace(str);
    return key;
}

char *extract_value(char **str) {
    char *start = *str;
    while (**str && **str != ',' && **str != '}') (*str)++;
    size_t len = *str - start;
    char *value = (char *)malloc(len + 1);
    strncpy(value, start, len);
    value[len] = '\0';
    return value;
}

JSONValue *parse_json(const char *input) {
    char *str = strdup(input);
    trim_whitespace(&str);

    JSONValue *head = NULL, *tail = NULL;

    while (*str) {
        if (*str == '{') {
            str++;
            continue;
        }
        if (*str == '}') {
            break;
        }
        
        JSONValue *new_value = (JSONValue *)malloc(sizeof(JSONValue));
        new_value->key = extract_key(&str);
        trim_whitespace(&str);
        new_value->value = extract_value(&str);
        new_value->next = NULL;

        if (head == NULL) {
            head = new_value;
            tail = new_value;
        } else {
            tail->next = new_value;
            tail = new_value;
        }
        trim_whitespace(&str);
        
        if (*str == ',') str++;
    }

    free(str);
    return head;
}

void free_json(JSONValue *json) {
    while (json) {
        JSONValue *temp = json;
        json = json->next;
        free(temp->key);
        free(temp->value);
        free(temp);
    }
}

void print_json(JSONValue *json) {
    printf("{\n");
    while (json) {
        printf("  \"%s\": \"%s\"", json->key, json->value);
        json = json->next;
        if (json) 
            printf(",\n");
        else 
            printf("\n");
    }
    printf("}\n");
}

int main() {
    const char *json_str = "{\"name\":\"John Doe\",\"age\":\"30\",\"city\":\"New York\"}";
    JSONValue *parsed_json = parse_json(json_str);

    print_json(parsed_json);
    
    free_json(parsed_json);
    return 0;
}