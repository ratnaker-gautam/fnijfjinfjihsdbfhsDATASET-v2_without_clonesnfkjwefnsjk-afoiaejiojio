//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char data[MAX_SIZE];
    int size;
} String;

String* createString(char* str) {
    String* newString = (String*) malloc(sizeof(String));
    newString->size = strlen(str);
    strcpy(newString->data, str);
    return newString;
}

void deleteString(String* str) {
    free(str);
}

int search(String* haystack, String* needle) {
    int i, j;
    for (i = 0; i <= haystack->size - needle->size; i++) {
        for (j = 0; j < needle->size; j++) {
            if (haystack->data[i + j]!= needle->data[j]) {
                break;
            }
        }
        if (j == needle->size) {
            return i;
        }
    }
    return -1;
}

int main() {
    String* haystack = createString("The quick brown fox jumps over the lazy dog");
    String* needle = createString("fox");
    int result = search(haystack, needle);
    if (result!= -1) {
        printf("Found '%s' at position %d\n", needle->data, result);
    } else {
        printf("Did not find '%s'\n", needle->data);
    }
    deleteString(haystack);
    deleteString(needle);
    return 0;
}