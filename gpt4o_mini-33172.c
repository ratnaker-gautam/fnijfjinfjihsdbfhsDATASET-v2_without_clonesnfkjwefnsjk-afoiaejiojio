//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 10000
#define MAX_STRING_LENGTH 20

void generate_strings(char arr[][MAX_STRING_LENGTH], int n) {
    const char charset[] = "abcdefghijklmnopqrstuvwxyz";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < MAX_STRING_LENGTH - 1; j++) {
            arr[i][j] = charset[rand() % (sizeof(charset) - 1)];
        }
        arr[i][MAX_STRING_LENGTH - 1] = '\0'; // null terminate the string
    }
}

int compare_strings(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

void sort_strings(char arr[][MAX_STRING_LENGTH], int n) {
    qsort(arr, n, sizeof(arr[0]), compare_strings);
}

void search_string(char arr[][MAX_STRING_LENGTH], int n, const char *key) {
    char **base = (char **)arr;
    char **found = (char **)bsearch(&key, base, n, sizeof(char *), compare_strings);
    if (found) {
        printf("Found: %s\n", *found);
    } else {
        printf("Not found: %s\n", key);
    }
}

void print_strings(char arr[][MAX_STRING_LENGTH], int n) {
    for (int i = 0; i < n; i++) {
        printf("%s\n", arr[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    
    char strings[SIZE][MAX_STRING_LENGTH];
    generate_strings(strings, SIZE);
  
    printf("Generated random strings:\n");
    print_strings(strings, 10); // printing only 10 for ease of viewing

    sort_strings(strings, SIZE);
    printf("\nSorted strings:\n");
    print_strings(strings, 10); // printing only 10 for ease of viewing

    char search_key[MAX_STRING_LENGTH] = "abcde"; // Modify as per testing need
    search_string(strings, SIZE, search_key);
  
    char search_key2[MAX_STRING_LENGTH] = "zzzzz"; // Modify as per testing need
    search_string(strings, SIZE, search_key2);
    
    return 0;
}