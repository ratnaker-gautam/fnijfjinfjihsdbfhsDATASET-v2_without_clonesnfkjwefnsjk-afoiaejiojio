//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000 // maximum size of the array
#define MAX_STRING_SIZE 100 // maximum size of each string in the array

// function to compare two strings
int compare_strings(char *str1, char *str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int min_len = (len1 < len2)? len1 : len2; // find the minimum length of the two strings

    for (int i = 0; i < min_len; i++) {
        if (str1[i]!= str2[i]) {
            return str1[i] - str2[i]; // return the difference between the two characters
        }
    }

    if (len1 < len2) {
        return -1; // str1 is less than str2
    } else if (len1 > len2) {
        return 1; // str1 is greater than str2
    } else {
        return 0; // str1 and str2 are equal
    }
}

// function to search for a string in an array of strings
int binary_search(char *arr[], int size, char *target) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = (left + right) / 2;
        int cmp = compare_strings(arr[mid], target);

        if (cmp == 0) {
            return mid; // target string found
        } else if (cmp < 0) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1; // target string not found
}

// main function
int main() {
    char arr[MAX_SIZE][MAX_STRING_SIZE];
    int size = 0;

    FILE *fp = fopen("strings.txt", "r"); // open the file containing the strings

    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    char line[MAX_STRING_SIZE];
    while (fgets(line, MAX_STRING_SIZE, fp)!= NULL) {
        strcpy(arr[size], line); // copy the string to the array
        size++;
    }

    fclose(fp); // close the file

    char target[MAX_STRING_SIZE];
    printf("Enter a string to search for: ");
    scanf("%s", target);

    int result = binary_search(arr, size, target);

    if (result == -1) {
        printf("String not found.\n");
    } else {
        printf("String found at index %d.\n", result);
    }

    return 0;
}