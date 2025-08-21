//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1024

// Function to print a message and exit the program
void error(char* msg) {
    printf("Error: %s\n", msg);
    exit(1);
}

// Function to reverse a string
void reverse(char* str) {
    int i, j;
    char temp;
    for(i=0, j=strlen(str)-1; i<j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to check if a string is a palindrome
int isPalindrome(char* str) {
    int i, j;
    char temp;
    for(i=0, j=strlen(str)-1; i<j; i++, j--) {
        if(tolower(str[i])!= tolower(str[j])) {
            return 0;
        }
    }
    return 1;
}

// Function to generate a random string
void generateRandomString(char* str) {
    int i;
    for(i=0; i<MAX_SIZE; i++) {
        str[i] = rand() % 26 + 'a';
    }
    str[MAX_SIZE-1] = '\0';
}

// Function to count the number of vowels in a string
int countVowels(char* str) {
    int count = 0;
    while(*str) {
        if(tolower(*str) == 'a' || tolower(*str) == 'e' || tolower(*str) == 'i' || tolower(*str) == 'o' || tolower(*str) == 'u') {
            count++;
        }
        str++;
    }
    return count;
}

int main() {
    char input[MAX_SIZE];
    char reversed[MAX_SIZE];
    int numVowels;
    int isPal;
    srand(time(NULL));

    // Prompt user for input
    printf("Enter a string: ");
    fgets(input, MAX_SIZE, stdin);

    // Remove trailing newline character
    input[strcspn(input, "\n")] = '\0';

    // Reverse the input string
    reverse(input);

    // Count the number of vowels in the reversed string
    numVowels = countVowels(input);

    // Check if the reversed string is a palindrome
    isPal = isPalindrome(input);

    // Print the results
    printf("Reversed string: %s\n", input);
    printf("Number of vowels: %d\n", numVowels);
    if(isPal) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}