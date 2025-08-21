//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int isPalindrome(char* str);
void reverseString(char* str);

int main(int argc, char* argv[])
{
    char input[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character
    if (isPalindrome(input))
        printf("Palindrome\n");
    else
        printf("Not a palindrome\n");
    return 0;
}

int isPalindrome(char* str)
{
    int i, j;
    char temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (!isalnum(str[i])) {
            i++;
            continue;
        }
        if (!isalnum(str[j])) {
            j--;
            continue;
        }
        if (tolower(str[i])!= tolower(str[j]))
            return 0;
    }
    return 1;
}

void reverseString(char* str)
{
    int i, j;
    char temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}