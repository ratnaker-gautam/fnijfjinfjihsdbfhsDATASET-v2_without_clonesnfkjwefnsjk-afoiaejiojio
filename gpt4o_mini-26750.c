//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_LENGTH 1024
#define MAX_KEY_LENGTH 256
#define MAX_VALUE_LENGTH 256

// Structure to hold key-value pairs
typedef struct KeyValue {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    struct KeyValue* next;
} KeyValue;

// Function to create a new KeyValue node
KeyValue* createKeyValue(char* key, char* value) {
    KeyValue* newNode = (KeyValue*)malloc(sizeof(KeyValue));
    if (!newNode) exit(1);

    strncpy(newNode->key, key, MAX_KEY_LENGTH);
    strncpy(newNode->value, value, MAX_VALUE_LENGTH);
    newNode->next = NULL;
    
    return newNode;
}

// Function to trim white spaces from both ends
char* trimWhitespace(char* str) {
    char* end;
    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return str; 
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = 0;
    return str;
}

// Function to parse JSON string
KeyValue* parseJSON(const char* jsonString) {
    KeyValue* head = NULL;
    KeyValue* tail = NULL;
    
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    
    const char* ptr = jsonString;
    while (*ptr) {
        // Skip non-first characters
        while (*ptr && (*ptr != '"' && *ptr != '{' && *ptr != '}')) {
            ptr++;
        }
        
        // If we encounter a valid key
        if (*ptr == '"') {
            ptr++; // skip '"'
            char* keyStart = ptr;
            while (*ptr && *ptr != '"') ptr++;
            strncpy(key, trimWhitespace(keyStart), MAX_KEY_LENGTH);
            key[ptr - keyStart] = '\0'; // null-terminate
            
            // Move to value
            ptr += 2; // Skip the next '"'
            char* valueStart = ptr;
            while (*ptr && *ptr != ',' && *ptr != '}') ptr++;
            strncpy(value, trimWhitespace(valueStart), MAX_VALUE_LENGTH);
            value[ptr - valueStart] = '\0'; // null-terminate
            
            // Create a new key-value pair
            KeyValue* newNode = createKeyValue(key, value);
            if (head == NULL) {
                head = newNode;
                tail = newNode;
            } else {
                tail->next = newNode;
                tail = newNode;
            }
        }
        ptr++;
    }

    return head;
}

// Function to print the key-value pairs
void printKeyValuePairs(KeyValue* head) {
    while (head) {
        printf("Key: %s, Value: %s\n", head->key, head->value);
        head = head->next;
    }
}

// Free allocated memory
void freeKeyValueList(KeyValue* head) {
    KeyValue* temp;
    while (head) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    // Sample JSON string
    const char* jsonString = "{\"name\": \"Alice\", \"age\": \"30\","
                             "\"city\": \"Wonderland\", \"isStudent\": \"false\"}";
    
    printf("Parsing JSON: %s\n\n", jsonString);
    
    KeyValue* pairs = parseJSON(jsonString);
    
    printf("Parsed Key-Value Pairs:\n");
    printKeyValuePairs(pairs);
    
    // Clean up allocated memory
    freeKeyValueList(pairs);
    
    return 0;
}