//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRINGS 50
#define STRING_SIZE 100

typedef struct {
    char str[STRING_SIZE];
    int length;
} StringStruct;

StringStruct *stringPool = NULL;
int numStrings = 0;

void initStringPool() {
    int i;
    stringPool = (StringStruct*) calloc(MAX_STRINGS, sizeof(StringStruct));
    if (stringPool == NULL) {
        printf("ERROR: Failed to allocate memory for string pool!\n");
        exit(EXIT_FAILURE);
    }
    for (i = 0; i < MAX_STRINGS; i++) {
        stringPool[i].length = 0;
    }
}

int getFreeStringIndex() {
    int i;
    for (i = 0; i < MAX_STRINGS; i++) {
        if (stringPool[i].length == 0) {
            return i;
        }
    }
    return -1;
}

StringStruct* createString(const char *src) {
    int idx = getFreeStringIndex();
    if (idx < 0) {
        printf("ERROR: No free strings in the pool!\n");
        return NULL;
    }
    strncpy(stringPool[idx].str, src, STRING_SIZE);
    stringPool[idx].length = strlen(src);
    return &stringPool[idx];
}

void printStringPool() {
    int i;
    printf("\nString Pool:\n");
    for (i = 0; i < numStrings; i++) {
        printf("[%d] %s\n", i, stringPool[i].str);
    }
}

int main() {
    srand(time(NULL));
    initStringPool();

    StringStruct *str1 = createString("Hello World!");
    StringStruct *str2 = createString("Foo Bar!");
    StringStruct *str3 = createString("Baz Qux!");

    if (str1 == NULL || str2 == NULL || str3 == NULL) {
        printf("ERROR: Failed to create strings!\n");
        exit(EXIT_FAILURE);
    }

    numStrings += 3;

    printf("\nCreated strings:\n");
    printf("[0] %s\n", str1->str);
    printf("[1] %s\n", str2->str);
    printf("[2] %s\n", str3->str);

    StringStruct *str4 = createString("Wibble!");

    if (str4 == NULL) {
        printf("ERROR: Failed to create string!\n");
        exit(EXIT_FAILURE);
    }

    numStrings += 1;

    printf("\nNew string added:\n");
    printStringPool();

    free(stringPool);
    printf("\nString pool freed.\n");

    return 0;
}