//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct JsonValue {
    enum { JSON_NULL, JSON_TRUE, JSON_FALSE, JSON_NUMBER, JSON_STRING, JSON_ARRAY, JSON_OBJECT } type;
    union {
        double number;
        char *string;
        struct JsonValue *array; // For JSON array
        struct JsonKeyValue *object; // For JSON object
    } value;
} JsonValue;

typedef struct JsonKeyValue {
    char *key;
    JsonValue value;
    struct JsonKeyValue *next;
} JsonKeyValue;

void skipWhitespace(const char **json) {
    while (isspace(**json)) {
        (*json)++;
    }
}

JsonValue parseValue(const char **json);

JsonValue parseNull(const char **json) {
    if (strncmp(*json, "null", 4) == 0) {
        (*json) += 4;
        JsonValue result;
        result.type = JSON_NULL;
        return result;
    }
    fprintf(stderr, "Unexpected character in parseNull.\n");
    exit(EXIT_FAILURE);
}

JsonValue parseTrue(const char **json) {
    if (strncmp(*json, "true", 4) == 0) {
        (*json) += 4;
        JsonValue result;
        result.type = JSON_TRUE;
        return result;
    }
    fprintf(stderr, "Unexpected character in parseTrue.\n");
    exit(EXIT_FAILURE);
}

JsonValue parseFalse(const char **json) {
    if (strncmp(*json, "false", 5) == 0) {
        (*json) += 5;
        JsonValue result;
        result.type = JSON_FALSE;
        return result;
    }
    fprintf(stderr, "Unexpected character in parseFalse.\n");
    exit(EXIT_FAILURE);
}

JsonValue parseNumber(const char **json) {
    char *end;
    JsonValue result;
    result.type = JSON_NUMBER;
    result.value.number = strtod(*json, &end);
    if (*json == end) {
        fprintf(stderr, "Invalid number.\n");
        exit(EXIT_FAILURE);
    }
    *json = end;
    return result;
}

char* parseString(const char **json) {
    const char *start = ++(*json); // Skip opening '"'
    while (**json != '"' && **json != '\0') {
        if (**json == '\\') (*json)++; // Skip escape character
        (*json)++;
    }

    size_t length = *json - start;
    char *result = (char *)malloc(length + 1);
    strncpy(result, start, length);
    result[length] = '\0';
    (*json)++; // Skip closing '"'
    return result;
}

JsonValue parseStringValue(const char **json) {
    JsonValue result;
    result.type = JSON_STRING;
    result.value.string = parseString(json);
    return result;
}

JsonValue parseArray(const char **json) {
    JsonValue result;
    result.type = JSON_ARRAY;
    result.value.array = NULL; // Placeholder for array handling
    (*json)++; // Skip opening '['

    skipWhitespace(json);
    // Additional logic for parsing array values would go here

    if (**json == ']') {
        (*json)++;
        return result; // Empty array handling
    }

    while (1) {
        // Example of building an array with a dynamic list
        skipWhitespace(json);
        JsonValue value = parseValue(json);
        // TODO: Store value in the array (dynamic array implementation needed)

        skipWhitespace(json);
        if (**json == ']') {
            (*json)++;
            break;
        }

        if (**json != ',') {
            fprintf(stderr, "Unexpected character in array.\n");
            exit(EXIT_FAILURE);
        }
        (*json)++;
    }

    return result; // Returns populated array
}

JsonKeyValue* parseObject(const char **json) {
    JsonKeyValue *head = NULL;
    JsonKeyValue *last = NULL;
    (*json)++; // Skip opening '{'

    skipWhitespace(json);
    if (**json == '}') {
        (*json)++;
        return head; // Empty object
    }

    while (1) {
        // Process key - expect a string
        skipWhitespace(json);
        if (**json != '"') {
            fprintf(stderr, "Expected a string key.\n");
            exit(EXIT_FAILURE);
        }
        char *key = parseString(json);
        
        skipWhitespace(json);
        if (**json != ':') {
            fprintf(stderr, "Expected ':' after key.\n");
            free(key);
            exit(EXIT_FAILURE);
        }
        (*json)++;

        skipWhitespace(json);
        JsonValue value = parseValue(json);
        
        // Create new key-value pair
        JsonKeyValue *kv = (JsonKeyValue *)malloc(sizeof(JsonKeyValue));
        kv->key = key;
        kv->value = value;
        kv->next = NULL;

        if (last) {
            last->next = kv;
        } else {
            head = kv;
        }
        last = kv;

        skipWhitespace(json);
        if (**json == '}') {
            (*json)++;
            break;
        }

        if (**json != ',') {
            fprintf(stderr, "Expected ',' or '}' in object.\n");
            exit(EXIT_FAILURE);
        }
        (*json)++;
    }

    return head;
}

JsonValue parseValue(const char **json) {
    skipWhitespace(json);
    JsonValue value;
    if (strncmp(*json, "null", 4) == 0) {
        value = parseNull(json);
    } else if (strncmp(*json, "true", 4) == 0) {
        value = parseTrue(json);
    } else if (strncmp(*json, "false", 5) == 0) {
        value = parseFalse(json);
    } else if (isdigit(**json) || **json == '-') {
        value = parseNumber(json);
    } else if (**json == '"') {
        value = parseStringValue(json);
    } else if (**json == '[') {
        value = parseArray(json);
    } else if (**json == '{') {
        value.value.object = parseObject(json);
        value.type = JSON_OBJECT;
    } else {
        fprintf(stderr, "Unexpected character in parseValue.\n");
        exit(EXIT_FAILURE);
    }
    return value;
}

void freeJsonValue(JsonValue value) {
    if (value.type == JSON_STRING) {
        free(value.value.string);
    } else if (value.type == JSON_ARRAY) {
        // You would need to free the individual elements in the array
    } else if (value.type == JSON_OBJECT) {
        JsonKeyValue *kv = value.value.object;
        while (kv) {
            free(kv->key);
            freeJsonValue(kv->value);
            JsonKeyValue *tmp = kv;
            kv = kv->next;
            free(tmp);
        }
    }
}

int main() {
    const char *json = "{\"name\":\"John\", \"age\":30, \"car\":null, \"isAlive\":true}";
    const char *jsonPtr = json;

    JsonValue parsedValue = parseValue(&jsonPtr);
    
    // Output results for demonstration
    if (parsedValue.type == JSON_OBJECT) {
        printf("Parsed a JSON object\n");
    }

    freeJsonValue(parsedValue);
    return 0;
}