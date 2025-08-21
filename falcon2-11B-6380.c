//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define MAX_DICT_SIZE 256
#define MAX_CODE_SIZE 8

#define DICT_IN_MEMORY 1
#define DICT_ON_DISK 0

typedef struct {
    int code;
    char *string;
} DICT_ENTRY;

typedef struct {
    DICT_ENTRY dict[MAX_DICT_SIZE];
    int dictSize;
} DICT;

typedef struct {
    DICT dict;
    char input[MAX_INPUT_SIZE];
    char output[MAX_INPUT_SIZE];
    int inputSize;
    int outputSize;
} COMPRESSION;

void initDICT(DICT *dict) {
    memset(dict, 0, sizeof(DICT));
    dict->dictSize = 0;
}

int isInDict(DICT *dict, char *str) {
    for (int i = 0; i < dict->dictSize; i++) {
        if (strcmp(dict->dict[i].string, str) == 0) {
            return 1;
        }
    }
    return 0;
}

void addToDict(DICT *dict, char *str) {
    if (dict->dictSize < MAX_DICT_SIZE) {
        DICT_ENTRY newEntry;
        newEntry.code = dict->dictSize;
        strcpy(newEntry.string, str);
        dict->dict[dict->dictSize] = newEntry;
        dict->dictSize++;
    }
}

void compress(COMPRESSION *compression) {
    DICT *dict = &(compression->dict);
    int inputSize = compression->inputSize;
    int outputSize = 0;

    char *input = compression->input;
    char *output = compression->output;

    for (int i = 0; i < inputSize; i++) {
        if (isInDict(dict, input + i)) {
            output[outputSize++] = dict->dict[i].code;
        } else {
            addToDict(dict, input + i);
            output[outputSize++] = 0;
        }
    }
    output[outputSize++] = 0;

    compression->outputSize = outputSize;
}

int main() {
    COMPRESSION compression;
    initDICT(&(compression.dict));

    printf("Enter input string: ");
    fgets(compression.input, MAX_INPUT_SIZE, stdin);
    compression.input[strlen(compression.input) - 1] = '\0';

    compress(&compression);

    printf("Compressed string: %s\n", compression.output);

    return 0;
}