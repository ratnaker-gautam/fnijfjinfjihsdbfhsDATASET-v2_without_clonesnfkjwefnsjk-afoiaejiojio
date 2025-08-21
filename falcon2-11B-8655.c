//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to print a JSON object
void printObject(const char* json, size_t len) {
    const char* ptr = json;
    while (*ptr!= '\0') {
        if (*ptr == '{') {
            printf("{");
        } else if (*ptr == '}') {
            printf("}");
        } else {
            printf("%c", *ptr);
        }
        ptr++;
    }
    printf("\n");
}

// Function to parse a JSON string
void parseJSON(const char* json, size_t len) {
    const char* ptr = json;
    while (*ptr!= '\0') {
        if (*ptr == '\"') {
            ptr++;
            while (*ptr!= '\"') {
                printf("%c", *ptr);
                ptr++;
            }
            ptr++;
        } else if (*ptr == ':') {
            ptr++;
            while (*ptr!= '\0' && *ptr!= ':') {
                printf("%c", *ptr);
                ptr++;
            }
            printf(": ");
        } else if (*ptr == ',') {
            ptr++;
        } else if (*ptr == '{') {
            printf("{\n");
            ptr++;
            while (*ptr!= '}') {
                printf("%c", *ptr);
                ptr++;
                if (*ptr == '\n') {
                    printf("\n");
                }
            }
            printf("}\n");
        } else if (*ptr == '}') {
            ptr++;
        } else if (*ptr == '[' && *(ptr + 1) == '[') {
            printf("[");
            ptr++;
            while (*ptr!= ']') {
                printf("%c", *ptr);
                ptr++;
                if (*ptr == '\n') {
                    printf("\n");
                }
            }
            printf("]\n");
        } else if (*ptr == ']' && *(ptr + 1) == ']') {
            ptr++;
        } else {
            printf("%c", *ptr);
        }
        ptr++;
    }
}

int main() {
    const char* json = "{\"key\": \"value\"}";
    size_t jsonLen = strlen(json);
    printObject(json, jsonLen);
    printf("\n");
    parseJSON(json, jsonLen);
    return 0;
}