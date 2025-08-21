//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to check if a string is a palindrome
bool is_palindrome(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len/2; i++) {
        if (tolower(str[i])!= tolower(str[len-i-1])) {
            return false;
        }
    }
    return true;
}

// Function to scan a file for viruses
void scan_file(FILE* fp, char* virus_name) {
    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        int line_len = strlen(line);
        for (int i = 0; i < line_len; i++) {
            if (isalpha(line[i])) {
                line[i] = tolower(line[i]);
            }
        }
        if (is_palindrome(line)) {
            printf("Possible virus found: %s\n", virus_name);
        }
    }
}

int main() {
    // Example virus name
    char* virus_name = "EKANS";

    // Open input file
    FILE* fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Scan file for viruses
    scan_file(fp, virus_name);

    // Close input file
    fclose(fp);

    return 0;
}