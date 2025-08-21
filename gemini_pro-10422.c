//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the JSON token types
enum JSONTokenType {
    JSON_NULL,
    JSON_FALSE,
    JSON_TRUE,
    JSON_NUMBER,
    JSON_STRING,
    JSON_OBJECT,
    JSON_ARRAY,
};

// Define the JSON parser structure
struct JSONParser {
    // The input JSON string
    char *input;

    // The current position in the input string
    int pos;

    // The current token type
    enum JSONTokenType token;

    // The value of the current token
    union {
        long long number;
        char *string;
    } value;
};

// Initialize the JSON parser
void JSONParser_init(struct JSONParser *parser, char *input) {
    parser->input = input;
    parser->pos = 0;
    parser->token = JSON_NULL;
}

// Get the next token from the input
void JSONParser_next(struct JSONParser *parser) {
    // Skip whitespace
    while (parser->input[parser->pos] == ' ' || parser->input[parser->pos] == '\n' || parser->input[parser->pos] == '\r' || parser->input[parser->pos] == '\t') {
        parser->pos++;
    }

    // Check for the end of the input
    if (parser->input[parser->pos] == '\0') {
        parser->token = JSON_NULL;
        return;
    }

    // Get the first character of the token
    char c = parser->input[parser->pos];

    // Determine the token type based on the first character
    switch (c) {
        case 'n':
            parser->token = JSON_NULL;
            parser->pos += 4;  // "null"
            break;
        case 'f':
            parser->token = JSON_FALSE;
            parser->pos += 5;  // "false"
            break;
        case 't':
            parser->token = JSON_TRUE;
            parser->pos += 4;  // "true"
            break;
        case '"':
            parser->token = JSON_STRING;
            parser->pos++;  // Skip the opening quotation mark
            parser->value.string = parser->input + parser->pos;  // Remember the start of the string
            while (parser->input[parser->pos] != '"') {  // Keep reading until we find the closing quotation mark
                parser->pos++;
            }
            parser->input[parser->pos] = '\0';  // Null-terminate the string
            parser->pos++;  // Skip the closing quotation mark
            break;
        case '-':
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            parser->token = JSON_NUMBER;
            parser->value.number = strtoll(parser->input + parser->pos, NULL, 10);  // Convert the number to a long long
            while (parser->input[parser->pos] >= '0' && parser->input[parser->pos] <= '9') {  // Keep reading until we find a non-digit character
                parser->pos++;
            }
            break;
        case '{':
            parser->token = JSON_OBJECT;
            parser->pos++;  // Skip the opening brace
            break;
        case '[':
            parser->token = JSON_ARRAY;
            parser->pos++;  // Skip the opening bracket
            break;
        default:
            parser->token = JSON_NULL;  // Unknown token
            break;
    }
}

// Get the value of the current token
void JSONParser_get_value(struct JSONParser *parser) {
    switch (parser->token) {
        case JSON_NULL:
            break;
        case JSON_FALSE:
            break;
        case JSON_TRUE:
            break;
        case JSON_NUMBER:
            printf("Number: %lld\n", parser->value.number);
            break;
        case JSON_STRING:
            printf("String: %s\n", parser->value.string);
            break;
        case JSON_OBJECT:
            printf("Object:\n");
            while (parser->token != JSON_NULL) {
                JSONParser_next(parser);
                if (parser->token == JSON_STRING) {
                    printf("  Key: %s\n", parser->value.string);
                    JSONParser_next(parser);
                    JSONParser_get_value(parser);
                }
            }
            break;
        case JSON_ARRAY:
            printf("Array:\n");
            while (parser->token != JSON_NULL) {
                JSONParser_next(parser);
                JSONParser_get_value(parser);
            }
            break;
    }
}

// Parse the JSON string
void JSONParser_parse(struct JSONParser *parser) {
    JSONParser_next(parser);
    JSONParser_get_value(parser);
}

int main() {
    // The JSON string to parse
    char *json = "{\"name\":\"John Doe\",\"age\":30,\"occupation\":\"Software Engineer\"}";

    // Create a JSON parser
    struct JSONParser parser;
    JSONParser_init(&parser, json);

    // Parse the JSON string
    JSONParser_parse(&parser);

    return 0;
}