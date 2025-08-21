//Falcon2-11B DATASET v1.0 Category: String manipulation ; Style: calm
#include <stdio.h>
#include <string.h>

// Function to reverse a string
void reverseString(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to count the number of vowels in a string
int countVowels(char* str) {
    int count = 0;
    for (int i = 0; str[i]!= '\0'; i++) {
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u') {
            count++;
        }
    }
    return count;
}

// Function to find the first occurrence of a substring
char* findSubstring(char* str, char* sub) {
    int len = strlen(str);
    int subLen = strlen(sub);
    for (int i = 0; i <= len - subLen; i++) {
        if (strncmp(str + i, sub, subLen) == 0) {
            return str + i;
        }
    }
    return NULL;
}

int main() {
    char str1[] = "Hello, World!";
    char str2[] = "GeeksforGeeks";

    // Reversing the string
    reverseString(str1);
    printf("Reversed String: %s\n", str1);

    // Counting the number of vowels
    int vowelCount1 = countVowels(str1);
    printf("Number of vowels in '%s': %d\n", str1, vowelCount1);

    // Finding the first occurrence of a substring
    char* result = findSubstring(str2, "Geeks");
    if (result!= NULL) {
        printf("Substring 'Geeks' found at index: %d\n", (int)result - (int)str2);
    } else {
        printf("Substring 'Geeks' not found\n");
    }

    return 0;
}