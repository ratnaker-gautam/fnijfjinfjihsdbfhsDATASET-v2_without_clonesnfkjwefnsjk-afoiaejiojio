//Code Llama-13B DATASET v1.0 Category: Text processing ; Style: Claude Shannon
// C Text processing example program in a Claude Shannon style
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to remove duplicate characters from a string
void remove_duplicates(char* str) {
    int i, j, len = strlen(str);
    char temp[len];
    temp[0] = str[0];
    j = 1;
    for (i = 1; i < len; i++) {
        if (str[i] != temp[j - 1]) {
            temp[j] = str[i];
            j++;
        }
    }
    temp[j] = '\0';
    strcpy(str, temp);
}

// Function to count the frequency of each character in a string
int* count_frequency(char* str) {
    int i, j, len = strlen(str);
    int freq[256];
    for (i = 0; i < 256; i++) {
        freq[i] = 0;
    }
    for (i = 0; i < len; i++) {
        freq[(int)str[i]]++;
    }
    return freq;
}

// Function to compress a string
void compress(char* str) {
    int i, len = strlen(str);
    char temp[len];
    int* freq = count_frequency(str);
    int j = 0;
    for (i = 0; i < len; i++) {
        if (freq[i] > 0) {
            temp[j] = str[i];
            j++;
            temp[j] = freq[i] + '0';
            j++;
        }
    }
    temp[j] = '\0';
    strcpy(str, temp);
    free(freq);
}

// Function to decompress a string
void decompress(char* str) {
    int i, len = strlen(str);
    char temp[len];
    int j = 0;
    for (i = 0; i < len; i++) {
        if (str[i] >= '0' && str[i] <= '9') {
            temp[j] = str[i - 1];
            j++;
            for (int k = 0; k < str[i] - '0'; k++) {
                temp[j] = str[i - 1];
                j++;
            }
        } else {
            temp[j] = str[i];
            j++;
        }
    }
    temp[j] = '\0';
    strcpy(str, temp);
}

// Main function
int main() {
    char str[] = "Hello, World!";
    remove_duplicates(str);
    compress(str);
    decompress(str);
    printf("%s\n", str);
    return 0;
}