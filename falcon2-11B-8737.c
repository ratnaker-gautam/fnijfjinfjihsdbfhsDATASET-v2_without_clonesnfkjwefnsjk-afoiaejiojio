//Falcon2-11B DATASET v1.0 Category: Text processing ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert a string to lowercase
void toLowerCase(char* str) {
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = str[i] + 32;
        }
    }
}

// Function to count the number of occurrences of a character in a string
int countChar(char* str, char c) {
    int count = 0;
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == c) {
            count++;
        }
    }
    return count;
}

int main() {
    char str1[100];
    char str2[100];
    char str3[100];

    printf("Enter the first string: ");
    fgets(str1, sizeof(str1), stdin);
    printf("Enter the second string: ");
    fgets(str2, sizeof(str2), stdin);
    printf("Enter the third string: ");
    fgets(str3, sizeof(str3), stdin);

    toLowerCase(str1);
    toLowerCase(str2);
    toLowerCase(str3);

    int count1 = countChar(str1, 'a');
    int count2 = countChar(str2, 'b');
    int count3 = countChar(str3, 'c');

    printf("Number of 'a's in str1: %d\n", count1);
    printf("Number of 'b's in str2: %d\n", count2);
    printf("Number of 'c's in str3: %d\n", count3);

    return 0;
}