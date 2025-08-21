//Falcon-180B DATASET v1.0 Category: Text processing ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string
void reverseString(char* str) {
    int i, j;
    char temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = *(str + i);
        *(str + i) = *(str + j);
        *(str + j) = temp;
    }
}

// Function to count the number of vowels in a string
int countVowels(char* str) {
    int count = 0;
    char vowels[] = {'a', 'e', 'i', 'o', 'u', 'A', 'E', 'I', 'O', 'U'};
    int i;
    for (i = 0; str[i]!= '\0'; i++) {
        int j;
        for (j = 0; j < 10; j++) {
            if (str[i] == vowels[j]) {
                count++;
                break;
            }
        }
    }
    return count;
}

int main() {
    FILE* fp;
    char ch;
    char line[100];

    // Open the file for reading
    fp = fopen("example.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), fp)!= NULL) {
        // Reverse the line
        reverseString(line);

        // Count the number of vowels in the line
        int vowelCount = countVowels(line);

        // Output the reversed line and vowel count
        printf("Reversed line: %s\n", line);
        printf("Number of vowels: %d\n\n", vowelCount);
    }

    // Close the file
    fclose(fp);

    return 0;
}