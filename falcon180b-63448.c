//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void generate_random_string(char* str, int length) {
    const char alphanum[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    for (int i = 0; i < length; i++) {
        str[i] = alphanum[rand() % (sizeof(alphanum) - 1)];
    }
    str[length] = '\0';
}

void reverse_string(char* str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

void replace_substring(char* str, char* sub, char* rep) {
    char* pos = strstr(str, sub);
    while (pos!= NULL) {
        strcpy(pos, rep);
        pos += strlen(rep);
        pos = strstr(pos, sub);
    }
}

void convert_to_uppercase(char* str) {
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        str[i] = toupper(str[i]);
    }
}

int main() {
    srand(time(NULL));

    char str1[MAX_LENGTH] = "Hello, World!";
    char str2[MAX_LENGTH] = "This is a random string.";
    char str3[MAX_LENGTH] = "";

    printf("Original strings:\n");
    printf("str1: %s\n", str1);
    printf("str2: %s\n", str2);
    printf("str3: %s\n", str3);

    generate_random_string(str3, strlen(str2));
    printf("\nRandom string generated:\n");
    printf("str3: %s\n", str3);

    reverse_string(str1);
    printf("\nString reversed:\n");
    printf("str1: %s\n", str1);

    replace_substring(str2, "random", "unique");
    printf("\nSubstring replaced:\n");
    printf("str2: %s\n", str2);

    convert_to_uppercase(str3);
    printf("\nString converted to uppercase:\n");
    printf("str3: %s\n", str3);

    return 0;
}