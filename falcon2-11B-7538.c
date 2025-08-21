//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: careful
#include <stdio.h>
#include <string.h>

#define MAX_JSON_SIZE 4096
#define MAX_KEY_LENGTH 256
#define MAX_VALUE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Json;

int is_key_valid(const char* key) {
    if (key[0] == '"') {
        return 1;
    }
    return 0;
}

Json* parse_json(const char* json_str) {
    Json* json = (Json*)malloc(sizeof(Json));
    int i, j, length;
    char* token;

    if (json == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }

    memset(json->key, 0, MAX_KEY_LENGTH);
    memset(json->value, 0, MAX_VALUE_LENGTH);

    i = 0;
    j = 0;
    length = strlen(json_str);

    while (i < length) {
        if (json_str[i] == '}') {
            if (is_key_valid(json->key)) {
                json->key[j] = '\0';
                json->value[j] = '\0';
                break;
            } else {
                printf("Invalid key format\n");
                free(json);
                return NULL;
            }
        } else if (json_str[i] == ',') {
            if (is_key_valid(json->key)) {
                json->key[j] = '\0';
                j = 0;
            } else {
                printf("Invalid key format\n");
                free(json);
                return NULL;
            }
        } else if (json_str[i] == ':') {
            if (is_key_valid(json->key)) {
                j = 0;
            } else {
                printf("Invalid key format\n");
                free(json);
                return NULL;
            }
        } else if (json_str[i] == '"') {
            if (j!= 0) {
                printf("Invalid value format\n");
                free(json);
                return NULL;
            }
            j = 0;
            token = (char*)malloc(MAX_VALUE_LENGTH * sizeof(char));
            if (token == NULL) {
                printf("Memory allocation failed\n");
                free(json);
                return NULL;
            }
            while (i < length && json_str[i]!= '"') {
                if (i >= length - 1) {
                    printf("Unterminated string\n");
                    free(json);
                    free(token);
                    return NULL;
                }
                token[j] = json_str[i++];
                j++;
            }
            token[j] = '\0';
            j = 0;
            if (strcmp(token, "null") == 0) {
                strcpy(json->value, "null");
            } else {
                strcpy(json->value, token);
            }
        } else {
            if (j!= 0) {
                printf("Invalid value format\n");
                free(json);
                return NULL;
            }
            j = 0;
            token = (char*)malloc(MAX_VALUE_LENGTH * sizeof(char));
            if (token == NULL) {
                printf("Memory allocation failed\n");
                free(json);
                return NULL;
            }
            while (i < length && json_str[i]!= ',') {
                if (i >= length - 1) {
                    printf("Invalid key format\n");
                    free(json);
                    free(token);
                    return NULL;
                }
                token[j] = json_str[i++];
                j++;
            }
            token[j] = '\0';
            j = 0;
            strcpy(json->key, token);
        }
        i++;
    }
    return json;
}

int main() {
    const char* json_str = "{\"key\": \"value\"}";
    Json* json = parse_json(json_str);
    if (json!= NULL) {
        printf("Key: %s\n", json->key);
        printf("Value: %s\n", json->value);
        free(json);
    }
    return 0;
}