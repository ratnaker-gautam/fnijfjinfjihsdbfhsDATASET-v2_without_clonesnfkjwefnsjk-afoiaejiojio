//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_LENGTH 1024

typedef enum { JSON_NULL, JSON_FALSE, JSON_TRUE, JSON_NUMBER, JSON_STRING, JSON_OBJECT, JSON_ARRAY } JsonType;

typedef struct JsonValue {
    JsonType type;
    union {
        double number;        // For JSON_NUMBER
        char* string;        // For JSON_STRING
        struct JsonObject* object; // For JSON_OBJECT
        struct JsonArray* array;   // For JSON_ARRAY
    } value;
} JsonValue;

typedef struct JsonObject {
    char* key;
    JsonValue value;
    struct JsonObject* next;
} JsonObject;

typedef struct JsonArray {
    JsonValue value;
    struct JsonArray* next;
} JsonArray;

static int json_parse_value(JsonValue* val, const char** json);
static int json_parse_string(JsonValue* val, const char** json);
static int consume_whitespace(const char** json);
static int json_parse_number(JsonValue* val, const char** json);
static int json_parse_object(JsonValue* val, const char** json);
static int json_parse_array(JsonValue* val, const char** json);

static int consume_whitespace(const char** json) {
    while (isspace(**json)) {
        (*json)++;
    }
    return 0;
}

static int json_parse_number(JsonValue* val, const char** json) {
    char* endptr;
    val->type = JSON_NUMBER;
    val->value.number = strtod(*json, &endptr);
    if (endptr == *json) {
        return -1;  // Invalid number
    }
    *json = endptr;
    return 0;
}

static int json_parse_string(JsonValue* val, const char** json) {
    const char* start = ++(*json); // Skip the initial quote
    while (**json != '\"' && **json != '\0') {
        (*json)++;
    }
    if (**json == '\0') {
        return -1;  // String not closed
    }
    size_t length = *json - start;
    val->type = JSON_STRING;
    val->value.string = (char*)malloc(length + 1);
    if (val->value.string == NULL) {
        return -1;  // Memory allocation failure
    }
    strncpy(val->value.string, start, length);
    val->value.string[length] = '\0';
    (*json)++; // Skip the closing quote
    return 0;
}

static int json_parse_object(JsonValue* val, const char** json) {
    val->type = JSON_OBJECT;
    val->value.object = NULL;
    JsonObject* last = NULL;

    if (**json != '{') return -1;
    (*json)++; // skip '{'

    consume_whitespace(json);
    if (**json == '}') {
        (*json)++;
        return 0; // Empty object
    }

    while (1) {
        JsonObject* new_object = (JsonObject*) malloc(sizeof(JsonObject));
        if (new_object == NULL) return -1;  // Memory issue

        if (json_parse_string((JsonValue*)&new_object->key, json) == -1) {
            free(new_object);
            return -1; // Failed to parse string
        }

        consume_whitespace(json);
        if (**json != ':') {
            free(new_object);
            return -1; // Expected ':'
        }
        (*json)++; // Skip ':'

        consume_whitespace(json);
        if (json_parse_value(&new_object->value, json) == -1) {
            free(new_object);
            return -1; // Failed to parse value
        }

        new_object->next = NULL;

        if (last == NULL) {
            val->value.object = new_object;
        } else {
            last->next = new_object;
        }
        last = new_object;

        consume_whitespace(json);
        if (**json == '}') {
            (*json)++;
            break; // End of object
        }
        if (**json != ',') {
            free(new_object);
            return -1; // Expected ','
        }
        (*json)++; // Skip ','
        consume_whitespace(json);
    }
    return 0;
}

static int json_parse_array(JsonValue* val, const char** json) {
    val->type = JSON_ARRAY;
    JsonArray* last = NULL;
    val->value.array = NULL;

    if (**json != '[') return -1;
    (*json)++; // skip '['

    consume_whitespace(json);
    if (**json == ']') {
        (*json)++;
        return 0; // Empty array
    }

    while (1) {
        JsonArray* new_element = (JsonArray*)malloc(sizeof(JsonArray));
        if (new_element == NULL) return -1; // Memory error

        if (json_parse_value(&new_element->value, json) == -1) {
            free(new_element);
            return -1; // Failed to parse value
        }

        new_element->next = NULL;
        
        if (last == NULL) {
            val->value.array = new_element;
        } else {
            last->next = new_element;
        }
        last = new_element;

        consume_whitespace(json);
        if (**json == ']') {
            (*json)++;
            break; // End of array
        }
        if (**json != ',') {
            free(new_element);
            return -1; // Expected ','
        }
        (*json)++; // Skip ','
        consume_whitespace(json);
    }
    return 0;
}

static int json_parse_value(JsonValue* val, const char** json) {
    consume_whitespace(json);
    switch (**json) {
        case 'n':
            if (strncmp(*json, "null", 4) == 0) {
                val->type = JSON_NULL;
                *json += 4;
                return 0;
            }
            return -1;
        case 't':
            if (strncmp(*json, "true", 4) == 0) {
                val->type = JSON_TRUE;
                *json += 4;
                return 0;
            }
            return -1;
        case 'f':
            if (strncmp(*json, "false", 5) == 0) {
                val->type = JSON_FALSE;
                *json += 5;
                return 0;
            }
            return -1;
        case '\"':
            return json_parse_string(val, json);
        case '{':
            return json_parse_object(val, json);
        case '[':
            return json_parse_array(val, json);
        default:
            return json_parse_number(val, json);
    }
}

void free_json_value(JsonValue* val) {
    switch (val->type) {
        case JSON_STRING:
            free(val->value.string);
            break;
        case JSON_OBJECT:
            {
                JsonObject* obj = val->value.object;
                while (obj) {
                    JsonObject* next = obj->next;
                    free(obj->key);
                    free_json_value(&obj->value);
                    free(obj);
                    obj = next;
                }
            }
            break;
        case JSON_ARRAY:
            {
                JsonArray* arr = val->value.array;
                while (arr) {
                    JsonArray* next = arr->next;
                    free_json_value(&arr->value);
                    free(arr);
                    arr = next;
                }
            }
            break;
        default:
            break; // no additional cleanup needed
    }
}

int main(void) {
    const char* json_string = "{\"name\":\"John\", \"age\":30, \"is_student\":false, \"skills\":[\"C\", \"Python\", \"JavaScript\"], \"address\":{\"city\":\"New York\", \"zip\":\"10001\"}}";
    JsonValue value;
    
    if (json_parse_value(&value, &json_string) == 0) {
        printf("JSON parsed successfully.\n");
        free_json_value(&value);
    } else {
        printf("Failed to parse JSON.\n");
    }
    return 0;
}