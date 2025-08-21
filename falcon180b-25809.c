//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void merge_sort(char *arr, int left, int right);
int compare_strings(char *str1, char *str2);

int main() {
    char input_string[1000];
    char *word_array[1000];
    int num_words = 0;

    // Prompt user for input string
    printf("Enter an input string: ");
    fgets(input_string, sizeof(input_string), stdin);

    // Remove newline character from input string
    input_string[strcspn(input_string, "\n")] = '\0';

    // Tokenize input string into array of words
    char *token = strtok(input_string, " ");
    while (token!= NULL) {
        word_array[num_words] = token;
        num_words++;
        token = strtok(NULL, " ");
    }

    // Sort array of words
    merge_sort(word_array, 0, num_words - 1);

    // Print sorted array of words
    for (int i = 0; i < num_words; i++) {
        printf("%s ", word_array[i]);
    }

    return 0;
}

// Merge sort function
void merge_sort(char *arr, int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// Merge function
void merge(char *arr, int left, int mid, int right) {
    char temp[1000];
    int i = left;
    int j = mid + 1;
    int k = 0;

    while (i <= mid && j <= right) {
        if (compare_strings(arr[i], arr[j]) <= 0) {
            strcpy(temp, arr[i]);
            i++;
        } else {
            strcpy(temp, arr[j]);
            j++;
        }
        strcpy(arr[k], temp);
        k++;
    }

    while (i <= mid) {
        strcpy(arr[k], arr[i]);
        i++;
        k++;
    }

    while (j <= right) {
        strcpy(arr[k], arr[j]);
        j++;
        k++;
    }
}

// Compare strings function
int compare_strings(char *str1, char *str2) {
    return strcmp(str1, str2);
}