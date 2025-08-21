//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_STRING_LENGTH 1000
#define NUM_STRINGS 10

typedef struct {
    char str[MAX_STRING_LENGTH];
    int len;
} StringStat;

void generateRandomString(char* str) {
    int length = rand() % 50 + 50;
    for (int i = 0; i < length; i++) {
        str[i] = 'a' + rand() % 26;
    }
    str[length] = '\0';
}

StringStat createStringStat(char* str) {
    StringStat ss;
    strcpy(ss.str, str);
    ss.len = strlen(str);
    return ss;
}

double stringMeanLength() {
    StringStat strings[NUM_STRINGS];
    double sum = 0.0;

    srand(time(NULL));
    for (int i = 0; i < NUM_STRINGS; i++) {
        char str[MAX_STRING_LENGTH];
        generateRandomString(str);
        strings[i] = createStringStat(str);
        sum += strings[i].len;
    }

    return sum / NUM_STRINGS;
}

void printStringStats(StringStat* strings, int numStrings) {
    for (int i = 0; i < numStrings; i++) {
        printf("String %d: %s, Length: %d\n", i, strings[i].str, strings[i].len);
    }
}

int main() {
    double meanLength = stringMeanLength();
    printf("Mean length of %d randomly generated strings: %.2f\n", NUM_STRINGS, meanLength);

    StringStat strings[NUM_STRINGS];
    printStringStats(strings, NUM_STRINGS);

    return 0;
}