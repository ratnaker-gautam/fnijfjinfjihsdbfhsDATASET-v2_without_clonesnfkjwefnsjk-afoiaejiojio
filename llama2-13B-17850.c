//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1024

void safe_strcat(char *dest, const char *src) {
    int dest_len = strlen(dest);
    int src_len = strlen(src);
    if (dest_len + src_len > MAX_LENGTH) {
        printf("Safe strcat exceeds maximum length of %d\n", MAX_LENGTH);
        return;
    }
    strcat(dest, src);
}

int main() {
    char message[MAX_LENGTH];
    char *ptr;

    // Safe strcat example 1
    strcpy(message, "Hello ");
    safe_strcat(message, "world!");
    printf("Message: %s\n", message);

    // Safe strcat example 2
    strcpy(message, "How are you ");
    safe_strcat(message, "today?");
    printf("Message: %s\n", message);

    // Safe strcat example 3
    strcpy(message, "I am feeling ");
    safe_strcat(message, "great today!");
    printf("Message: %s\n", message);

    // Safe strcat example 4
    strcpy(message, "The quick brown ");
    safe_strcat(message, "fox jumps over the lazy dog");
    printf("Message: %s\n", message);

    // Safe strcat example 5
    strcpy(message, "The rain in Spain stays ");
    safe_strcat(message, "mainly in the plain");
    printf("Message: %s\n", message);

    // Safe strcat example 6
    strcpy(message, "The sun is shining bright ");
    safe_strcat(message, "and warm today");
    printf("Message: %s\n", message);

    return 0;
}