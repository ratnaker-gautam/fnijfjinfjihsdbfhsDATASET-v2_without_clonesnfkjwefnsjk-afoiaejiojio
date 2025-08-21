//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_LENGTH 1024

typedef enum { JSON_NULL, JSON_TRUE, JSON_FALSE, JSON_NUMBER, JSON_STRING, JSON_OBJECT, JSON_ARRAY } JsonType;

typedef struct JsonValue JsonValue;

struct JsonValue {
    JsonType type;
    union {
        char* string;
        double number;
        struct {
            char** keys;
            JsonValue** values;
            size_t size;
        } object;
        struct {
            JsonValue** elements;
            size_t size;
        } array;
    } as;
};

// Function prototypes
JsonValue* parse_json(const char* json);
void free_json(JsonValue* json);
void print_json(const JsonValue* json, int indent);

// Helper functions
char* trim_whitespace(const char* str) {
    while (isspace((unsigned char)*str)) str++;
    return strdup(str);
}

char* parse_string(const char** json); 
double parse_number(const char** json);
JsonValue* parse_object(const char** json);
JsonValue* parse_array(const char** json);
JsonValue* parse_value(const char** json);

// Main parser function
JsonValue* parse_json(const char* json) {
    const char* pointer = trim_whitespace(json);
    JsonValue* value = parse_value(&pointer);
    if (pointer == NULL || *pointer != '\0') {
        free_json(value);
        return NULL;
    }
    return value;
}

JsonValue* parse_value(const char** json) {
    if (**json == '{') {
        return parse_object(json);
    } else if (**json == '[') {
        return parse_array(json);
    } else if (**json == '"') {
        JsonValue* value = (JsonValue*)malloc(sizeof(JsonValue));
        value->type = JSON_STRING;
        value->as.string = parse_string(json);
        return value;
    } else if (isdigit(**json) || **json == '-') {
        JsonValue* value = (JsonValue*)malloc(sizeof(JsonValue));
        value->type = JSON_NUMBER;
        value->as.number = parse_number(json);
        return value;
    } else {
        // Handle true, false, and null
        if (strncmp(*json, "true", 4) == 0) {
            (*json) += 4;
            JsonValue* value = (JsonValue*)malloc(sizeof(JsonValue));
            value->type = JSON_TRUE;
            return value;
        } else if (strncmp(*json, "false", 5) == 0) {
            (*json) += 5;
            JsonValue* value = (JsonValue*)malloc(sizeof(JsonValue));
            value->type = JSON_FALSE;
            return value;
        } else if (strncmp(*json, "null", 4) == 0) {
            (*json) += 4;
            JsonValue* value = (JsonValue*)malloc(sizeof(JsonValue));
            value->type = JSON_NULL;
            return value;
        }
    }
    return NULL;
}

char* parse_string(const char** json) {
    (*json)++;  // Skip opening '"'
    const char* start = *json;
    while (**json != '"') {
        if (**json == '\\') (*json)++;  // Skip the escape character
        (*json)++;
    }
    size_t length = *json - start;
    char* result = (char*)malloc(length + 1);
    strncpy(result, start, length);
    result[length] = '\0';
    (*json)++; // Skip closing '"'
    return result;
}

double parse_number(const char** json) {
    char* end;
    double number = strtod(*json, &end);
    *json = end;
    return number;
}

JsonValue* parse_object(const char** json) {
    (*json)++;  // Skip opening '{'
    JsonValue* obj = (JsonValue*)malloc(sizeof(JsonValue));
    obj->type = JSON_OBJECT;
    obj->as.object.keys = (char**)malloc(sizeof(char*) * 16); // initial capacity
    obj->as.object.values = (JsonValue**)malloc(sizeof(JsonValue*) * 16);
    obj->as.object.size = 0;
  
    while (**json != '}') {
        if (obj->as.object.size >= 16) {
            // Dynamic array resizing could be implemented here
        }
        char* key = parse_string(json);
        (*json)++;  // Skip the ':'
        JsonValue* value = parse_value(json);
        obj->as.object.keys[obj->as.object.size] = key;
        obj->as.object.values[obj->as.object.size] = value;
        obj->as.object.size++;
        if (**json == ',') (*json)++;  // Skip the ','
    }
    (*json)++;  // Skip closing '}'
    return obj;
}

JsonValue* parse_array(const char** json) {
    (*json)++;  // Skip opening '['
    JsonValue* array = (JsonValue*)malloc(sizeof(JsonValue));
    array->type = JSON_ARRAY;
    array->as.array.elements = (JsonValue**)malloc(sizeof(JsonValue*) * 16);
    array->as.array.size = 0;

    while (**json != ']') {
        JsonValue* value = parse_value(json);
        array->as.array.elements[array->as.array.size++] = value;
        if (**json == ',') (*json)++;  // Skip the ','
    }
    (*json)++;  // Skip closing ']'
    return array;
}

// Freeing memory for JSON objects
void free_json(JsonValue* json) {
    if (!json) return;

    switch (json->type) {
        case JSON_STRING:
            free(json->as.string);
            break;
        case JSON_OBJECT:
            for (size_t i = 0; i < json->as.object.size; i++) {
                free(json->as.object.keys[i]);
                free_json(json->as.object.values[i]);
            }
            free(json->as.object.keys);
            free(json->as.object.values);
            break;
        case JSON_ARRAY:
            for (size_t i = 0; i < json->as.array.size; i++) {
                free_json(json->as.array.elements[i]);
            }
            free(json->as.array.elements);
            break;
        default:
            break;
    }
    free(json);
}

// Print formatted JSON
void print_json(const JsonValue* json, int indent) {
    switch (json->type) {
        case JSON_NULL:
            printf("null");
            break;
        case JSON_TRUE:
            printf("true");
            break;
        case JSON_FALSE:
            printf("false");
            break;
        case JSON_NUMBER:
            printf("%g", json->as.number);
            break;
        case JSON_STRING:
            printf("\"%s\"", json->as.string);
            break;
        case JSON_ARRAY:
            printf("[\n");
            for (size_t i = 0; i < json->as.array.size; i++) {
                for (int j = 0; j < indent + 1; j++) printf("\t");
                print_json(json->as.array.elements[i], indent + 1);
                if (i < json->as.array.size - 1) printf(",\n");
            }
            printf("\n");
            for (int j = 0; j < indent; j++) printf("\t");
            printf("]");
            break;
        case JSON_OBJECT:
            printf("{\n");
            for (size_t i = 0; i < json->as.object.size; i++) {
                for (int j = 0; j < indent + 1; j++) printf("\t");
                printf("\"%s\": ", json->as.object.keys[i]);
                print_json(json->as.object.values[i], indent + 1);
                if (i < json->as.object.size - 1) printf(",\n");
            }
            printf("\n");
            for (int j = 0; j < indent; j++) printf("\t");
            printf("}");
            break;
    }
}

// Test the JSON parser
int main() {
    const char* json_sample = "{ \"name\": \"John\", \"age\": 30, \"isStudent\": false, \"scores\": [85, 90, 75], \"address\": { \"city\": \"New York\", \"zip\": \"10001\" } }";
    JsonValue* parsed_json = parse_json(json_sample);
  
    if (parsed_json) {
        printf("Parsed JSON:\n");
        print_json(parsed_json, 0);
        printf("\n");
        free_json(parsed_json);
    } else {
        printf("Failed to parse JSON.\n");
    }

    return 0;
}