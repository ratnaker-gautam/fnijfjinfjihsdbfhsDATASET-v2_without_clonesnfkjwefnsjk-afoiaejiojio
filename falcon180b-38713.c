//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

// Function prototypes
void extract_keywords(char* line, char* keywords[], int num_keywords);
int compare_strings(char* str1, char* str2);

int main() {
    char line[MAX_WORD_LENGTH];
    char* keywords[] = {"programmer", "developer", "engineer"};
    int num_keywords = sizeof(keywords)/sizeof(keywords[0]);

    while (fgets(line, MAX_WORD_LENGTH, stdin)!= NULL) {
        extract_keywords(line, keywords, num_keywords);
    }

    return 0;
}

void extract_keywords(char* line, char* keywords[], int num_keywords) {
    int i = 0;
    char* word = strtok(line, " ");

    while (word!= NULL && i < num_keywords) {
        for (int j = 0; j < num_keywords; j++) {
            if (compare_strings(word, keywords[j]) == 0) {
                printf("%s\n", word);
                break;
            }
        }

        word = strtok(NULL, " ");
        i++;
    }
}

int compare_strings(char* str1, char* str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);

    if (len1 == len2) {
        return strcmp(str1, str2);
    } else {
        return len1 - len2;
    }
}