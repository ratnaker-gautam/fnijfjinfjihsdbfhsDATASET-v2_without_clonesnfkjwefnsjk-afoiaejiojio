//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LEN 128
#define MAX_VALUE_LEN 256
#define MAX_PAIRS 100

typedef enum { JSON_STRING, JSON_NUMBER, JSON_OBJECT, JSON_ARRAY, JSON_TRUE, JSON_FALSE, JSON_NULL } JsonType;

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
    JsonType type;
} JsonPair;

typedef struct {
    JsonPair pairs[MAX_PAIRS];
    int count;
} JsonObject;

void trim_whitespace(char *str) {
    char *end;

    // Trim leading space
    while (isspace((unsigned char)*str)) str++;

    if (*str == 0) return; // All spaces

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    end[1] = '\0';
}

void parse_string(const char **json, char *result) {
    (*json)++;  // Skip opening quote
    char *ptr = result;

    while (**json && **json != '\"') {
        if (**json == '\\') { // Handle escape sequences
            (*json)++;
            switch (**json) {
                case '\"': *ptr++ = '\"'; break;
                case '\\': *ptr++ = '\\'; break;
                case 'n': *ptr++ = '\n'; break;
                case 't': *ptr++ = '\t'; break;
                default: *ptr++ = **json;
            }
        } else {
            *ptr++ = **json;
        }
        (*json)++;
    }
    *ptr = '\0';
    (*json)++;  // Skip closing quote
}

void parse_value(const char **json, JsonObject *obj, int *pair_index) {
    while (isspace(**json)) (*json)++;
    
    if (**json == '\"') {
        char str_val[MAX_VALUE_LEN];
        parse_string(json, str_val);
        strncpy(obj->pairs[*pair_index].value, str_val, MAX_VALUE_LEN);
        obj->pairs[*pair_index].type = JSON_STRING;
    } else if (isdigit(**json) || **json == '-') {
        char num_val[MAX_VALUE_LEN];
        int i = 0;

        while (isdigit(**json) || **json == '-' || **json == '.') {
            num_val[i++] = **json;
            (*json)++;
        }
        num_val[i] = '\0';
        strncpy(obj->pairs[*pair_index].value, num_val, MAX_VALUE_LEN);
        obj->pairs[*pair_index].type = JSON_NUMBER;
    } else if (strncmp(*json, "true", 4) == 0) {
        strcpy(obj->pairs[*pair_index].value, "true");
        obj->pairs[*pair_index].type = JSON_TRUE;
        *json += 4;
    } else if (strncmp(*json, "false", 5) == 0) {
        strcpy(obj->pairs[*pair_index].value, "false");
        obj->pairs[*pair_index].type = JSON_FALSE;
        *json += 5;
    } else if (strncmp(*json, "null", 4) == 0) {
        strcpy(obj->pairs[*pair_index].value, "null");
        obj->pairs[*pair_index].type = JSON_NULL;
        *json += 4;
    }
}

void parse_json(const char *json, JsonObject *obj) {
    while (*json) {
        while (isspace(*json)) json++;
        if (*json == '{') {
            json++;
            while (*json && *json != '}') {
                JsonPair *pair = &obj->pairs[obj->count];
                parse_string(&json, pair->key);
                while (isspace(*json)) json++;
                if (*json == ':') json++;
                parse_value(&json, obj, &obj->count);
                obj->count++;
                while (isspace(*json)) json++;
                if (*json == ',') json++;
            }
            if (*json == '}') json++;
        } else {
            json++;
        }
    }
}

void print_json(const JsonObject *obj) {
    for (int i = 0; i < obj->count; ++i) {
        printf("Key: %s, Value: %s, Type: %d\n", 
               obj->pairs[i].key, 
               obj->pairs[i].value, 
               obj->pairs[i].type);
    }
}

int main() {
    const char *json_input = "{\"name\":\"John\", \"age\":\"30\", \"isStudent\":\"false\", \"courses\":null}";
    JsonObject json_object = { .count = 0 };

    parse_json(json_input, &json_object);
    print_json(&json_object);

    return 0;
}