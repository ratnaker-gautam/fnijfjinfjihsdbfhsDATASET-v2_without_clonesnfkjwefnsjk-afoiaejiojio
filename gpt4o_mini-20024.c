//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

void print_border();
void to_uppercase(char *line);
void to_lowercase(char *line);
void reverse_line(char *line);
void count_vowels(char *line);
void sort_lines(char lines[MAX_LINES][MAX_LENGTH], int line_count);

int main() {
    char lines[MAX_LINES][MAX_LENGTH];
    int line_count = 0;

    print_border();
    printf("Welcome to the Artistic Text Processor!\n");
    print_border();

    printf("Please enter text. Type 'END' to finish:\n");

    while (line_count < MAX_LINES) {
        fgets(lines[line_count], MAX_LENGTH, stdin);
        if (strcmp(lines[line_count], "END\n") == 0) {
            break;
        }
        line_count++;
    }

    char choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Convert to Uppercase\n");
        printf("2. Convert to Lowercase\n");
        printf("3. Reverse Each Line\n");
        printf("4. Count Vowels for Each Line\n");
        printf("5. Sort Lines\n");
        printf("6. Exit\n");
        printf("Enter your choice (1-6): ");
        
        scanf(" %c", &choice);
        getchar(); // Clear the newline from input buffer

        switch (choice) {
            case '1':
                for (int i = 0; i < line_count; i++) {
                    to_uppercase(lines[i]);
                    printf("%s", lines[i]);
                }
                break;
            case '2':
                for (int i = 0; i < line_count; i++) {
                    to_lowercase(lines[i]);
                    printf("%s", lines[i]);
                }
                break;
            case '3':
                for (int i = 0; i < line_count; i++) {
                    reverse_line(lines[i]);
                    printf("%s", lines[i]);
                }
                break;
            case '4':
                for (int i = 0; i < line_count; i++) {
                    printf("Vowel count in line %d: ", i + 1);
                    count_vowels(lines[i]);
                }
                break;
            case '5':
                sort_lines(lines, line_count);
                printf("Sorted lines:\n");
                for (int i = 0; i < line_count; i++) {
                    printf("%s", lines[i]);
                }
                break;
            case '6':
                printf("Exiting the Artistic Text Processor!\n");
                break;
            default:
                printf("Invalid choice, try again!\n");
                break;
        }

    } while (choice != '6');

    return 0;
}

void print_border() {
    printf("=====================================\n");
}

void to_uppercase(char *line) {
    for (int i = 0; line[i]; i++) {
        line[i] = toupper(line[i]);
    }
}

void to_lowercase(char *line) {
    for (int i = 0; line[i]; i++) {
        line[i] = tolower(line[i]);
    }
}

void reverse_line(char *line) {
    int len = strlen(line);
    char reversed[MAX_LENGTH];
    for (int i = 0; i < len; i++) {
        reversed[i] = line[len - 1 - i];
    }
    reversed[len] = '\0'; // Null terminate the string
    strcpy(line, reversed);
}

void count_vowels(char *line) {
    int count = 0;
    for (int i = 0; line[i]; i++) {
        char ch = tolower(line[i]);
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
            count++;
        }
    }
    printf("%d vowels\n", count);
}

void sort_lines(char lines[MAX_LINES][MAX_LENGTH], int line_count) {
    char temp[MAX_LENGTH];
    for (int i = 0; i < line_count - 1; i++) {
        for (int j = i + 1; j < line_count; j++) {
            if (strcmp(lines[i], lines[j]) > 0) {
                strcpy(temp, lines[i]);
                strcpy(lines[i], lines[j]);
                strcpy(lines[j], temp);
            }
        }
    }
}