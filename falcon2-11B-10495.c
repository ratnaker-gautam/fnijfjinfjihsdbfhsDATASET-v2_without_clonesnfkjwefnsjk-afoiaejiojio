//Falcon2-11B DATASET v1.0 Category: Text processing ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to count the frequency of each word in a string
int countWordFrequency(char* str) {
    int wordCount = 0;
    int wordFrequency[256] = {0}; // Array to store word frequencies
    
    for (int i = 0; str[i]!= '\0'; i++) {
        if (isalpha(str[i])) {
            if (wordFrequency[str[i]] == 0) {
                wordCount++;
            }
            wordFrequency[str[i]]++;
        }
    }
    
    return wordCount;
}

// Function to print the top 5 most frequent words
void printTopFiveWords(char* str, int wordCount) {
    int frequency[256] = {0}; // Array to store word frequencies
    int topFiveCount = 0; // Variable to keep track of the number of words printed
    
    for (int i = 0; i < wordCount; i++) {
        if (frequency[str[i]] > 0) {
            frequency[str[i]]--;
            if (topFiveCount < 5) {
                printf("%s: %d\n", str + i, frequency[str[i]]);
                topFiveCount++;
            }
        }
    }
}

int main() {
    // Open the text file for reading
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    
    // Read the content of the file into a string
    char str[10000] = "";
    fgets(str, sizeof(str), file);
    
    // Close the file
    fclose(file);
    
    // Count the frequency of each word in the string
    int wordCount = countWordFrequency(str);
    
    // Print the top 5 most frequent words
    printTopFiveWords(str, wordCount);
    
    return 0;
}