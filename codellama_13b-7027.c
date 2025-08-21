//Code Llama-13B DATASET v1.0 Category: String manipulation ; Style: all-encompassing
#include <stdio.h>
#include <string.h>

int main() {
    char str1[100] = "Hello World!";
    char str2[100];
    int i, j;

    // Copy the contents of str1 to str2
    strcpy(str2, str1);

    // Print the contents of str2
    printf("The contents of str2 are: %s\n", str2);

    // Append the string "!!" to str2
    strcat(str2, "!!");

    // Print the contents of str2 again
    printf("The contents of str2 are: %s\n", str2);

    // Find the length of str2
    int len = strlen(str2);

    // Print the length of str2
    printf("The length of str2 is: %d\n", len);

    // Replace the first occurrence of '!' with '*'
    for (i = 0; i < len; i++) {
        if (str2[i] == '!') {
            str2[i] = '*';
            break;
        }
    }

    // Print the contents of str2 again
    printf("The contents of str2 are: %s\n", str2);

    // Split the string into two substrings
    char *substr1 = strtok(str2, " ");
    char *substr2 = strtok(NULL, " ");

    // Print the substrings
    printf("The first substring is: %s\n", substr1);
    printf("The second substring is: %s\n", substr2);

    // Join the substrings back into a single string
    strcpy(str2, substr1);
    strcat(str2, " ");
    strcat(str2, substr2);

    // Print the contents of str2 again
    printf("The contents of str2 are: %s\n", str2);

    return 0;
}