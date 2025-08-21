//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_KEYWORDS 10

// Function to check if the message contains any spam keywords
int is_spam(char *message, char *keywords[], int num_keywords) {
    for (int i = 0; i < num_keywords; i++) {
        if (strstr(message, keywords[i]) != NULL) {
            return 1; // Spam detected
        }
    }
    return 0; // No spam detected
}

// Function to display the result
void display_result(int spam) {
    if (spam) {
        printf("Alert: The message is classified as SPAM!\n");
    } else {
        printf("The message is clean: No spam detected.\n");
    }
}

// Function to input keywords
void input_keywords(char *keywords[], int *num_keywords) {
    printf("Enter the number of spam keywords (max %d): ", MAX_KEYWORDS);
    scanf("%d", num_keywords);
    getchar(); // To consume the newline character

    if (*num_keywords > MAX_KEYWORDS) {
        *num_keywords = MAX_KEYWORDS;
        printf("Limit exceeded! Only the first %d keywords will be accepted.\n", MAX_KEYWORDS);
    }

    for (int i = 0; i < *num_keywords; i++) {
        printf("Enter keyword %d: ", i+1);
        fgets(keywords[i], 50, stdin);
        keywords[i][strcspn(keywords[i], "\n")] = '\0'; // Remove newline character
    }
}

// Main function
int main() {
    char *keywords[MAX_KEYWORDS];
    for (int i = 0; i < MAX_KEYWORDS; i++) {
        keywords[i] = malloc(50 * sizeof(char)); // Allocate memory for keywords
    }

    int num_keywords;
    input_keywords(keywords, &num_keywords);

    char message[MAX_MESSAGE_LENGTH];

    printf("Enter your message (max %d characters): ", MAX_MESSAGE_LENGTH);
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0'; // Remove newline character

    int spam_detected = is_spam(message, keywords, num_keywords);
    display_result(spam_detected);

    // Free the allocated memory
    for (int i = 0; i < MAX_KEYWORDS; i++) {
        free(keywords[i]);
    }

    return 0;
}