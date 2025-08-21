//Falcon-180B DATASET v1.0 Category: File handling ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

char *read_file(FILE *fp) {
    char ch;
    char *str = malloc(1);
    str[0] = '\0';
    while ((ch = fgetc(fp))!= EOF) {
        strcat(str, &ch);
    }
    return str;
}

void write_file(FILE *fp, char *str) {
    fprintf(fp, "%s", str);
}

int main() {
    FILE *fp;
    char *filename = "example.txt";
    char *content;
    int choice;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Cannot open file %s\n", filename);
        exit(1);
    }

    content = read_file(fp);
    printf("Original content:\n%s", content);

    while (1) {
        printf("\n");
        printf("1. Convert to uppercase\n");
        printf("2. Convert to lowercase\n");
        printf("3. Reverse the string\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            content = toupper(content);
            printf("Uppercase content:\n%s", content);
            break;
        case 2:
            content = tolower(content);
            printf("Lowercase content:\n%s", content);
            break;
        case 3:
            char *rev = malloc(strlen(content) + 1);
            strcpy(rev, content);
            for (int i = strlen(rev) - 1; i >= 0; i--) {
                rev[i] = rev[strlen(rev) - 1 - i];
            }
            printf("Reversed content:\n%s", rev);
            break;
        case 4:
            printf("Exiting program...\n");
            exit(0);
        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}