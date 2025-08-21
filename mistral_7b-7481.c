//MISTRAL-7B DATASET v1.0 Category: Error handling ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_SIZE 100
#define MAX_NUM_STRINGS 5

typedef struct StringPool {
    char str[MAX_STRING_SIZE];
    int len;
    int next;
} StringPool;

StringPool stringPool[MAX_NUM_STRINGS];
int stringIndex = 0;

void initStringPool() {
    for (int i = 0; i < MAX_NUM_STRINGS; i++) {
        stringPool[i].len = 0;
        stringPool[i].next = i + 1;
    }
    stringPool[MAX_NUM_STRINGS - 1].next = -1;
}

int addStringToPool(const char *str) {
    int i = stringIndex;

    while (stringPool[i].next != -1) {
        i = stringPool[i].next;

        if (stringPool[i].len + strlen(str) <= MAX_STRING_SIZE) {
            strcpy(&stringPool[i].str[stringPool[i].len], str);
            stringPool[i].len += strlen(str);
            return i;
        }
    }

    if (stringIndex < MAX_NUM_STRINGS - 1) {
        stringIndex++;

        strcpy(stringPool[stringIndex].str, str);
        stringPool[stringIndex].len = strlen(str);
        stringPool[stringIndex].next = -1;

        return stringIndex;
    }

    fprintf(stderr, "String pool is full!\n");
    return -1;
}

void printStringFromPool(int index) {
    if (index < 0 || index >= MAX_NUM_STRINGS) {
        fprintf(stderr, "Invalid index!\n");
        return;
    }

    printf("Index %d: \"%s\"\n", index, stringPool[index].str);
}

void printErrorAndExit(const char *errorMessage) {
    perror(errorMessage);
    exit(EXIT_FAILURE);
}

int main() {
    initStringPool();

    char *str1 = "Hello, world!";
    char *str2 = "This is another string.";

    int str1Index = addStringToPool(str1);
    int str2Index = addStringToPool(str2);

    if (str1Index == -1 || str2Index == -1) {
        printErrorAndExit("Error adding strings to the string pool.\n");
    }

    printf("Added strings to the string pool.\n");

    printStringFromPool(str1Index);
    printStringFromPool(str2Index);

    return EXIT_SUCCESS;
}