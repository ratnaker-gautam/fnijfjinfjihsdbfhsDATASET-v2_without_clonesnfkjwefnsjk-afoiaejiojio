//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRINGS 100
#define MAX_LENGTH 256

void getInputStrings(char strings[MAX_STRINGS][MAX_LENGTH], int *count);
void sortStrings(char strings[MAX_STRINGS][MAX_LENGTH], int count);
void displayStrings(char strings[MAX_STRINGS][MAX_LENGTH], int count);
void freeMemory(char **strings, int count);

int main() {
    char strings[MAX_STRINGS][MAX_LENGTH];
    int count = 0;

    getInputStrings(strings, &count);
    sortStrings(strings, count);
    displayStrings(strings, count);

    return 0;
}

// Function to get input strings from user.
void getInputStrings(char strings[MAX_STRINGS][MAX_LENGTH], int *count) {
    printf("Enter up to %d strings (type 'exit' to stop):\n", MAX_STRINGS);
    while (*count < MAX_STRINGS) {
        char buffer[MAX_LENGTH];
        printf("String %d: ", *count + 1);
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline character

        if (strcmp(buffer, "exit") == 0) {
            break;
        }
        
        strcpy(strings[*count], buffer);
        (*count)++;
    }
}

// Function to sort the strings using Bubble Sort.
void sortStrings(char strings[MAX_STRINGS][MAX_LENGTH], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (strcmp(strings[j], strings[j + 1]) > 0) {
                char temp[MAX_LENGTH];
                strcpy(temp, strings[j]);
                strcpy(strings[j], strings[j + 1]);
                strcpy(strings[j + 1], temp);
            }
        }
    }
}

// Function to display the sorted strings.
void displayStrings(char strings[MAX_STRINGS][MAX_LENGTH], int count) {
    printf("\nSorted Strings:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i + 1, strings[i]);
    }
}