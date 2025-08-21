//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 1024
#define MAX_KEY_SIZE 128
#define MAX_VALUE_SIZE 256

typedef struct JSONParser {
    char json[MAX_JSON_SIZE];
    int pos;
} JSONParser;

// Forward declarations
void skipWhitespace(JSONParser *parser);
int parseJSON(JSONParser *parser);
void parseObject(JSONParser *parser);
void parseArray(JSONParser *parser);
void parseValue(JSONParser *parser);
void parseString(JSONParser *parser);
char* parseNumber(JSONParser *parser);
void reportError(const char *message);

int main() {
    printf("🛠️ Welcome to the JSON Parser 3000! ⚡️\n");

    JSONParser parser;
    parser.pos = 0;

    printf("Please enter your JSON (max 1024 chars):\n");
    fgets(parser.json, MAX_JSON_SIZE, stdin);
    
    if (parseJSON(&parser)) {
        printf("🎉 JSON Parsed Successfully! 🎉\n");
    } else {
        printf("💥 JSON Parsing Failed! 💥\n");
    }
    
    return 0;
}

void skipWhitespace(JSONParser *parser) {
    while (isspace(parser->json[parser->pos])) {
        parser->pos++;
    }
}

int parseJSON(JSONParser *parser) {
    skipWhitespace(parser);
    if (parser->json[parser->pos] == '{') {
        printf("🔎 Found Object!\n");
        parseObject(parser);
    } else if (parser->json[parser->pos] == '[') {
        printf("🔍 Found Array!\n");
        parseArray(parser);
    } else {
        reportError("Invalid JSON: Expected '{' or '['");
        return 0;
    }
    return 1;
}

void parseObject(JSONParser *parser) {
    parser->pos++; // Skip '{'
    skipWhitespace(parser);
    
    while (parser->json[parser->pos] != '}') {
        parseString(parser);
        skipWhitespace(parser);
        if (parser->json[parser->pos] != ':') {
            reportError("Invalid Object: Expected ':'");
            return;
        }
        parser->pos++; // Skip ':'
        skipWhitespace(parser);
        parseValue(parser);
        skipWhitespace(parser);
        
        if (parser->json[parser->pos] == ',') {
            parser->pos++; // Skip ','
            skipWhitespace(parser);
        }
    }
    
    parser->pos++; // Skip '}'
}

void parseArray(JSONParser *parser) {
    parser->pos++; // Skip '['
    skipWhitespace(parser);
    
    while (parser->json[parser->pos] != ']') {
        parseValue(parser);
        skipWhitespace(parser);
        
        if (parser->json[parser->pos] == ',') {
            parser->pos++; // Skip ','
            skipWhitespace(parser);
        }
    }
    
    parser->pos++; // Skip ']'
}

void parseValue(JSONParser *parser) {
    if (parser->json[parser->pos] == '"') {
        parseString(parser);
    } else if (isdigit(parser->json[parser->pos]) || parser->json[parser->pos] == '-') {
        parseNumber(parser);
        printf("Parsed number!\n");
    } else if (parser->json[parser->pos] == '{') {
        parseObject(parser);
    } else if (parser->json[parser->pos] == '[') {
        parseArray(parser);
    } else {
        reportError("Invalid value");
    }
}

void parseString(JSONParser *parser) {
    char str[MAX_VALUE_SIZE];
    parser->pos++; // Skip '"'
    int i = 0;

    while (parser->json[parser->pos] != '"') {
        if (parser->json[parser->pos] == '\\') {
            parser->pos++; // Skip escape character
        }
        str[i++] = parser->json[parser->pos++];
    }
    
    str[i] = '\0'; // Null-terminate the string
    parser->pos++; // Skip '"'
    
    printf("Parsed string: %s\n", str);
}

char* parseNumber(JSONParser *parser) {
    char num[MAX_VALUE_SIZE];
    int i = 0;

    while (isdigit(parser->json[parser->pos]) || parser->json[parser->pos] == '-' || parser->json[parser->pos] == '.') {
        num[i++] = parser->json[parser->pos++];
    }
    
    num[i] = '\0'; // Null-terminate the number
    printf("Parsed number: %s\n", num);
    return strdup(num);
}

void reportError(const char *message) {
    fprintf(stderr, "🚨 Error: %s 🚨\n", message);
}