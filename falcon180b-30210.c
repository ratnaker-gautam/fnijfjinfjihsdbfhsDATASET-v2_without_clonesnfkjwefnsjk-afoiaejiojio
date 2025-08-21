//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Function to find the maximum suffix of a string that is also a prefix
int maxSuffix(char *str) {
    int i, j, maxLen = 0;
    for (i = 0; i < strlen(str); i++) {
        for (j = i; j < strlen(str); j++) {
            if (str[i]!= str[j]) {
                break;
            }
            if (j - i + 1 > maxLen) {
                maxLen = j - i + 1;
            }
        }
    }
    return maxLen;
}

// Function to find the longest common prefix of an array of strings
void longestCommonPrefix(char **strs, int n) {
    int i, j, len = 0;
    char *prefix = (char *)malloc(MAX_SIZE * sizeof(char));
    if (prefix == NULL) {
        printf("Memory error\n");
        exit(0);
    }
    for (i = 0; i < n; i++) {
        int suffixLen = maxSuffix(strs[i]);
        if (len == 0 || suffixLen > len) {
            len = suffixLen;
            strcpy(prefix, strs[i]);
        } else {
            int k = 0;
            while (k < len && strs[i][k] == prefix[k]) {
                k++;
            }
            if (k == len) {
                continue;
            } else {
                len = k;
                strcpy(prefix, strs[i]);
            }
        }
    }
    printf("Longest common prefix: %s\n", prefix);
    free(prefix);
}

int main() {
    char *strs[] = {"flower", "flow", "flight"};
    int n = sizeof(strs) / sizeof(strs[0]);
    longestCommonPrefix(strs, n);
    return 0;
}