//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

// Function to split a line into words
void split_line(char* line, char** words) {
    char* token = strtok(line, " ");
    int num_words = 0;

    while (token!= NULL) {
        words[num_words] = token;
        num_words++;
        token = strtok(NULL, " ");
    }
}

// Function to compare two strings (case insensitive)
int compare_strings(char* s1, char* s2) {
    int len1 = strlen(s1);
    int len2 = strlen(s2);

    if (len1!= len2) {
        return 0;
    }

    for (int i = 0; i < len1; i++) {
        if (tolower(s1[i])!= tolower(s2[i])) {
            return 0;
        }
    }

    return 1;
}

// Function to count the frequency of a word in an array of strings
int count_frequency(char** array, int size, char* word) {
    int count = 0;

    for (int i = 0; i < size; i++) {
        if (compare_strings(array[i], word)) {
            count++;
        }
    }

    return count;
}

int main() {
    FILE* file = fopen("romeo_and_juliet.txt", "r");

    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    char* words[100];

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        split_line(line, words);

        for (int i = 0; i < 100; i++) {
            if (words[i]!= NULL) {
                printf("%s ", words[i]);
            }
        }

        printf("\n");
    }

    fclose(file);

    return 0;
}