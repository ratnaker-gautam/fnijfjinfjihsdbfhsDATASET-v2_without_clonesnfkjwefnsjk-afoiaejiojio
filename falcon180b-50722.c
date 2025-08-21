//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024

// Function to clean up a string by removing all non-alphanumeric characters
char* clean_string(char* str) {
    char* clean_str = malloc(strlen(str) + 1);
    int i, j = 0;

    for (i = 0; i < strlen(str); i++) {
        if (isalnum(str[i])) {
            clean_str[j++] = tolower(str[i]);
        }
    }

    clean_str[j] = '\0';

    return clean_str;
}

// Function to compare two strings
int compare_strings(char* str1, char* str2) {
    int i, len1, len2;

    len1 = strlen(str1);
    len2 = strlen(str2);

    if (len1!= len2) {
        return 0;
    }

    for (i = 0; i < len1; i++) {
        if (str1[i]!= str2[i]) {
            return 0;
        }
    }

    return 1;
}

// Function to scan a file for viruses
void scan_file(FILE* fp, char* virus_list[]) {
    char line[MAX_LINE_LEN];
    int i, found_virus = 0;

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        line[strcspn(line, "\r\n")] = '\0'; // Remove newline character

        for (i = 0; virus_list[i]!= NULL; i++) {
            if (compare_strings(line, virus_list[i])) {
                printf("Virus found in line: %s\n", line);
                found_virus = 1;
                break;
            }
        }
    }

    if (!found_virus) {
        printf("No viruses found in file.\n");
    }
}

int main(int argc, char* argv[]) {
    FILE* fp;
    char* virus_list[] = {"This is a virus", "Virus123", "Another virus"};

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    scan_file(fp, virus_list);

    fclose(fp);

    return 0;
}