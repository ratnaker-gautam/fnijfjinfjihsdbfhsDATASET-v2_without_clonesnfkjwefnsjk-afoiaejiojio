//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100000
#define MAX_CODE 256

typedef struct {
    char *string;
    int length;
    int code;
} Dictionary;

Dictionary dictionary[MAX_LENGTH];
int nextCode = 0;
int numCodes = 0;

void initDictionary() {
    memset(dictionary, 0, sizeof(dictionary));
}

void buildDictionary(char *input) {
    int i, j;
    Dictionary *d;

    for (i = 0, j = 0; i < strlen(input); i++) {
        if (j == MAX_LENGTH) {
            printf("Dictionary is full!\n");
            exit(1);
        }
        d = &dictionary[j];
        if (d->string == NULL) {
            d->string = (char *) malloc(strlen(input) - i + 1);
            strcpy(d->string, input + i);
            d->length = strlen(d->string);
            d->code = nextCode++;
            numCodes++;
        } else if (strcmp(d->string, input + i) == 0) {
            d->code = nextCode++;
            numCodes++;
        }
        j++;
    }
}

void encode(char *input, char *output) {
    int i, j;
    Dictionary *d;

    for (i = 0; input[i]!= '\0'; i++) {
        d = &dictionary[input[i]];
        if (d->string == NULL) {
            sprintf(output + strlen(output), "%c", input[i]);
        } else {
            sprintf(output + strlen(output), "%d", d->code);
        }
    }
    output[strlen(output)] = '\0';
}

void decode(char *input) {
    int i, j;
    Dictionary *d;

    for (i = 0; input[i]!= '\0'; i += strlen(dictionary[input[i]].string)) {
        d = &dictionary[input[i]];
        printf("%s", d->string);
    }
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    initDictionary();

    printf("Enter the input string: ");
    fgets(input, MAX_LENGTH, stdin);

    buildDictionary(input);

    printf("Compressed string: ");
    encode(input, output);
    printf("%s\n", output);

    printf("Decompressed string: ");
    decode(output);
    printf("\n");

    return 0;
}