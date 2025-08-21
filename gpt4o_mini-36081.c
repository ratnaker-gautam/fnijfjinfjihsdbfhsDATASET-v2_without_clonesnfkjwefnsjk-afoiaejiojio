//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_STR_LEN 100
#define MAX_THREADS 10

typedef struct {
    char str[MAX_STR_LEN];
    int is_palindrome; // 1 if palindrome, 0 if not
} PalindromeCheck;

void *check_palindrome(void *arg) {
    PalindromeCheck *check = (PalindromeCheck *)arg;
    int len = strlen(check->str);
    int left = 0;
    int right = len - 1;

    // Convert to lowercase and ignore non-alphanumeric characters
    while (left < right) {
        while (left < right && !isalnum(check->str[left])) {
            left++;
        }
        while (right > left && !isalnum(check->str[right])) {
            right--;
        }
        if (tolower(check->str[left]) != tolower(check->str[right])) {
            check->is_palindrome = 0; // Not a palindrome
            return NULL;
        }
        left++;
        right--;
    }
    check->is_palindrome = 1; // It's a palindrome
    return NULL;
}

int main() {
    char input[MAX_STR_LEN];
    pthread_t threads[MAX_THREADS];
    PalindromeCheck checks[MAX_THREADS];
    int thread_count = 0;

    printf("Palindrome Checker (Type 'exit' to quit):\n");

    while (1) {
        printf("Enter a string: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        if (thread_count >= MAX_THREADS) {
            printf("Maximum threads reached! Please wait for ongoing checks to complete.\n");
            continue;
        }

        strcpy(checks[thread_count].str, input);
        checks[thread_count].is_palindrome = -1; // Default status

        // Create a thread
        if (pthread_create(&threads[thread_count], NULL, check_palindrome, &checks[thread_count]) != 0) {
            perror("Failed to create thread");
            continue;
        }
        
        // Increment thread count
        thread_count++;

        // Wait for threads to finish and report results
        for (int i = 0; i < thread_count; i++) {
            pthread_join(threads[i], NULL);
            if (checks[i].is_palindrome != -1) {
                printf("The string \"%s\" is %s\n", checks[i].str, checks[i].is_palindrome ? "a palindrome" : "not a palindrome");
            }
        }
        // Reset thread count after processing
        thread_count = 0;
    }

    // Clean up any remaining threads
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Exiting the Palindrome Checker. Goodbye!\n");

    return 0;
}