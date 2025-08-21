//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check if a character is a letter
int is_letter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

// Function to extract metadata from a file
void extract_metadata(FILE *file) {
    char line[1024];
    char author[1024] = "";
    char title[1024] = "";
    char date[1024] = "";
    char keywords[1024] = "";
    int in_metadata = 0;
    
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "<metadata>")) {
            in_metadata = 1;
        } else if (strstr(line, "</metadata>")) {
            in_metadata = 0;
        } else if (in_metadata) {
            char *token = strtok(line, " \t\n\r\f\v");
            while (token!= NULL) {
                if (is_letter(token[0])) {
                    if (strcmp(token, "author") == 0) {
                        strcpy(author, token);
                    } else if (strcmp(token, "title") == 0) {
                        strcpy(title, token);
                    } else if (strcmp(token, "date") == 0) {
                        strcpy(date, token);
                    } else if (strcmp(token, "keywords") == 0) {
                        strcpy(keywords, token);
                    }
                }
                token = strtok(NULL, " \t\n\r\f\v");
            }
        }
    }
    
    printf("Author: %s\n", author);
    printf("Title: %s\n", title);
    printf("Date: %s\n", date);
    printf("Keywords: %s\n", keywords);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    
    extract_metadata(file);
    fclose(file);
    
    return 0;
}