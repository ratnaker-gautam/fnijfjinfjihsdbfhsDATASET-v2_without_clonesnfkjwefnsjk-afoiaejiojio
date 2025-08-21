//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

typedef struct String {
    char str[MAX_LENGTH];
    int len;
} String;

String createString(const char *initVal) {
    String str;
    int i = 0;

    if (initVal == NULL) {
        str.len = 0;
    } else {
        str.len = strlen(initVal);
        strncpy(str.str, initVal, MAX_LENGTH);
    }

    for (; i < MAX_LENGTH; ++i) {
        if (str.str[i] != '\0') {
            str.str[i] = tolower(str.str[i]);
        } else {
            break;
        }
    }

    return str;
}

void reverseString(String *str) {
    int start = 0, end = str->len - 1;
    char temp;

    while (start < end) {
        temp = str->str[start];
        str->str[start] = str->str[end];
        str->str[end] = temp;
        ++start;
        --end;
    }
}

void capitalizeString(String *str) {
    for (int i = 0; i < str->len; ++i) {
        str->str[i] = toupper(str->str[i]);
    }
}

void concatenateStrings(String *dest, const String *src) {
    int destLen = dest->len, srcLen = src->len;

    if (destLen + srcLen >= MAX_LENGTH) {
        printf("Error: String concatenation result length exceeds MAX_LENGTH.\n");
        return;
    }

    strncat(dest->str, src->str, MAX_LENGTH - destLen);
    dest->len += srcLen;
}

void printString(const String *str) {
    for (int i = 0; i < str->len; ++i) {
        printf("%c", str->str[i]);
    }
    printf("\n");
}

int main() {
    String str1 = createString("hello world");
    String str2 = createString("foo bar");
    String str3;

    printString(&str1);

    reverseString(&str1);
    printString(&str1);

    capitalizeString(&str2);
    printString(&str2);

    concatenateStrings(&str3, &str1);
    concatenateStrings(&str3, &str2);
    printString(&str3);

    return 0;
}