//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LEN 100

typedef struct {
    char str[MAX_LEN];
    int len;
} HappyString;

void HappyInit(HappyString *happyStr) {
    happyStr->len = 0;
}

bool HappyIsFull(HappyString *happyStr) {
    return happyStr->len >= MAX_LEN;
}

void HappyAppendChar(HappyString *happyStr, char c) {
    if (HappyIsFull(happyStr)) {
        printf("Error: String is full.\n");
        return;
    }

    happyStr->str[happyStr->len] = c;
    happyStr->len++;
}

void HappyPrint(HappyString *happyStr) {
    printf("Your happy string: %s\n", happyStr->str);
}

void HappyToUpper(HappyString *happyStr) {
    for (int i = 0; i < happyStr->len; i++) {
        happyStr->str[i] = toupper(happyStr->str[i]);
    }
}

void HappyConcatenate(HappyString *dest, HappyString *src) {
    int destLen = dest->len;
    int srcLen = src->len;

    if (destLen + srcLen >= MAX_LEN) {
        printf("Error: Destination string is not long enough.\n");
        return;
    }

    memcpy(dest->str + destLen, src->str, srcLen * sizeof(char));
    dest->len += srcLen;
}

int main() {
    HappyString happyStr1;
    HappyString happyStr2;
    HappyInit(&happyStr1);
    HappyInit(&happyStr2);

    HappyAppendChar(&happyStr1, 'H');
    HappyAppendChar(&happyStr1, 'e');
    HappyAppendChar(&happyStr1, 'l');
    HappyAppendChar(&happyStr1, 'l');
    HappyAppendChar(&happyStr1, 'o');
    HappyAppendChar(&happyStr1, ' ');
    HappyAppendChar(&happyStr1, 'W');
    HappyAppendChar(&happyStr1, 'o');
    HappyAppendChar(&happyStr1, 'r');
    HappyAppendChar(&happyStr1, 'l');
    HappyAppendChar(&happyStr1, 'd');

    HappyPrint(&happyStr1);

    HappyInit(&happyStr2);
    HappyAppendChar(&happyStr2, 'H');
    HappyAppendChar(&happyStr2, 'i');
    HappyAppendChar(&happyStr2, ' ');
    HappyAppendChar(&happyStr2, 'M');
    HappyAppendChar(&happyStr2, 'y');
    HappyAppendChar(&happyStr2, ' ');
    HappyAppendChar(&happyStr2, 'A');
    HappyAppendChar(&happyStr2, ' ');
    HappyAppendChar(&happyStr2, 'S');
    HappyAppendChar(&happyStr2, 't');
    HappyAppendChar(&happyStr2, 'r');
    HappyAppendChar(&happyStr2, 'i');
    HappyAppendChar(&happyStr2, 'n');
    HappyAppendChar(&happyStr2, 'g');

    HappyPrint(&happyStr2);

    printf("Let's make them happy together! :)\n");
    HappyConcatenate(&happyStr1, &happyStr2);
    HappyPrint(&happyStr1);

    printf("Let's make them uppercase! :)\n");
    HappyToUpper(&happyStr1);
    HappyPrint(&happyStr1);

    return 0;
}