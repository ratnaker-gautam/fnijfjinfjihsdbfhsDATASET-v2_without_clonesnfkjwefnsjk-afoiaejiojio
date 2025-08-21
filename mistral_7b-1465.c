//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CHAR 256
#define TABLE_SIZE 27

// Custom Struct to store characters and their frequencies
typedef struct CharFreq {
    char ch;
    int freq;
} CharFreq;

void toLowerCase(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to initialize the frequency table
void initTable(CharFreq table[]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i].ch = i + 'A' + 65; // Assign ASCII values to the first 26 alphabets
        table[i].freq = 0;
    }

    table[TABLE_SIZE].ch = '\0'; // Null character to denote the end of the table
}

// Function to increment the frequency of a character
void incrementFreq(CharFreq *table, char ch) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i].ch == ch || table[i].ch == (char)(ch + 32)) { // Consider both lower and upper case
            table[i].freq++;
            return;
        }
    }
}

// Function to count the frequency of each character in the given string
void countChars(CharFreq table[], char *str) {
    toLowerCase(str); // Convert string to lowercase for easier comparison

    for (int i = 0; i < strlen(str); i++) {
        incrementFreq(table, str[i]);
    }
}

// Function to print the frequency table
void printTable(CharFreq table[]) {
    printf("\nCharacter Frequency Table:\n");

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i].ch != '\0') {
            printf("%c : %d\n", table[i].ch, table[i].freq);
        }
    }
}

int main() {
    CharFreq frequencyTable[TABLE_SIZE]; // Initialize the frequency table

    initTable(frequencyTable); // Initialize the table with zero frequencies

    char inputString[MAX_CHAR];
    printf("Enter a string: ");
    fgets(inputString, MAX_CHAR, stdin);

    countChars(frequencyTable, inputString); // Count the frequency of each character in the input string

    printTable(frequencyTable); // Print the frequency table

    return 0;
}