//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024

// Function to remove leading/trailing white spaces from a string
void trim(char* str) {
    int len = strlen(str);
    if (len == 0) {
        return;
    }

    char* start = str;
    while (isspace(*start)) {
        start++;
    }

    char* end = start + len - 1;
    while (isspace(*end)) {
        end--;
    }

    memmove(start, end+1, len - (end - start + 1));
    start[len - (end - start + 1)] = '\0';
}

// Function to split a string into an array of strings using a delimiter
int split(char* str, char delimiter, char* tokens[], int max_tokens) {
    int count = 0;
    char* token = strtok(str, delimiter);
    while (token!= NULL && count < max_tokens) {
        tokens[count] = token;
        count++;
        token = strtok(NULL, delimiter);
    }
    return count;
}

// Function to read a CSV file and print its contents
void read_csv(FILE* file) {
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        trim(line);
        if (line[0] == '#' || line[0] == '\0') {
            continue;
        }

        char* tokens[100];
        int num_tokens = split(line, ',', tokens, sizeof(tokens)/sizeof(tokens[0]));

        for (int i = 0; i < num_tokens; i++) {
            printf("%s ", tokens[i]);
        }
        printf("\n");
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <CSV file>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    read_csv(file);

    fclose(file);
    return 0;
}