//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_LEN 100

// Structure to hold thread data
typedef struct {
    char *string; // string to check
    int start;    // starting index
    int end;      // ending index
    int *result;  // result of palindrome check (1 for true, 0 for false)
} ThreadData;

// Function to convert a string to lowercase and remove non-alphanumeric characters
void preprocess_string(char *str) {
    char temp[MAX_LEN];
    int index = 0;
    
    for (int i = 0; str[i]; i++) {
        if (isalnum(str[i])) {
            temp[index++] = tolower(str[i]);
        }
    }
    temp[index] = '\0'; // Null-terminate the cleaned string
    strcpy(str, temp);  // Copy cleaned string back
}

// Function to check if a substring is a palindrome
void *check_palindrome(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int start = data->start;
    int end = data->end;
    char *str = data->string;
    
    while (start < end) {
        if (str[start] != str[end]) {
            *data->result = 0; // Not a palindrome
            return NULL;
        }
        start++;
        end--;
    }
    
    *data->result = 1; // Is a palindrome
    return NULL;
}

int main() {
    char input[MAX_LEN];
    int length;
    pthread_t thread;
    int is_palindrome = 1;

    printf("Enter a string to check if it's a palindrome: ");
    fgets(input, MAX_LEN, stdin);
    
    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Preprocess the string
    preprocess_string(input);

    length = strlen(input);

    if (length <= 1) {
        printf("The string is a palindrome.\n");
        return 0;
    }

    // Prepare data for the thread
    ThreadData data;
    data.string = input;
    data.start = 0;
    data.end = length - 1;
    data.result = &is_palindrome;

    // Create a thread to check the palindrome
    pthread_create(&thread, NULL, check_palindrome, &data);

    // Wait for the thread to finish
    pthread_join(thread, NULL);

    // Output the result
    if (is_palindrome) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}