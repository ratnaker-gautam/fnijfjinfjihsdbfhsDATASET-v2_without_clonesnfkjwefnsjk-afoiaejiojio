//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to remove all non-alphanumeric characters from a string
char* removeNonAlphanumeric(char* str) {
    char* result = malloc(strlen(str)+1);
    int i = 0;
    for (int j = 0; j < strlen(str); j++) {
        if (isalnum(str[j])) {
            result[i++] = tolower(str[j]);
        }
    }
    result[i] = '\0';
    return result;
}

// Function to count the frequency of each word in a string
void countWords(char* str) {
    char* word = strtok(str, " ");
    while (word!= NULL) {
        word = removeNonAlphanumeric(word);
        int count = 1;
        char* search = malloc(strlen(word)+1);
        strcpy(search, word);
        while (strstr(str, search)!= NULL) {
            count++;
            str = strstr(str, search) + strlen(search);
        }
        printf("%s: %d\n", word, count);
        free(search);
        word = strtok(NULL, " ");
    }
}

int main() {
    char* logFile = "example.log";
    FILE* fp = fopen(logFile, "r");
    if (fp == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }
    char* line = NULL;
    size_t len = 0;
    ssize_t read;
    while ((read = getline(&line, &len, fp))!= -1) {
        countWords(line);
    }
    free(line);
    fclose(fp);
    return 0;
}