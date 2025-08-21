//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80

// Function to print a string in the center of the screen
void print_center(char *str) {
    int len = strlen(str);
    int spaces = (MAX_WIDTH - len) / 2;
    for (int i = 0; i < spaces; i++) {
        printf(" ");
    }
    printf("%s", str);
    for (int i = 0; i < spaces; i++) {
        printf(" ");
    }
    printf("\n");
}

// Function to convert a character to its ASCII value
int char_to_ascii(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    } else if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    } else if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    } else {
        return -1;
    }
}

// Function to convert a string to ASCII art
void string_to_ascii(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        int ascii_val = char_to_ascii(str[i]);
        if (ascii_val!= -1) {
            printf("%c", ascii_val);
        } else {
            printf("%c", str[i]);
        }
    }
}

// Function to generate ASCII art from a text file
void generate_ascii_art(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    char line[MAX_WIDTH];
    while (fgets(line, MAX_WIDTH, file)!= NULL) {
        int len = strlen(line);
        if (len > MAX_WIDTH) {
            len = MAX_WIDTH;
        }
        for (int i = 0; i < len; i++) {
            int ascii_val = char_to_ascii(line[i]);
            if (ascii_val!= -1) {
                printf("%c", ascii_val);
            } else {
                printf("%c", line[i]);
            }
        }
        printf("\n");
    }

    fclose(file);
}

int main() {
    print_center("ASCII Art Generator");
    printf("\n");
    printf("Enter the name of the text file to convert to ASCII art: ");
    char filename[MAX_WIDTH];
    fgets(filename, MAX_WIDTH, stdin);
    filename[strcspn(filename, "\n")] = '\0';

    generate_ascii_art(filename);

    return 0;
}