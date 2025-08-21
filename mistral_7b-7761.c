//MISTRAL-7B DATASET v1.0 Category: System administration ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_FILENAME_LEN 255
#define NUM_FILES 10

int main() {
    pid_t pid;
    int i;
    char filename[MAX_FILENAME_LEN];
    char command[MAX_FILENAME_LEN];

    printf("Hello, I'm the Funny File Renamer!\n");
    printf("I will create some funny files in your home directory.\n");
    printf("Don't worry, I won't delete anything!\n");

    // Create some funny files
    for (i = 0; i < NUM_FILES; i++) {
        itoa(i, filename, 10);
        strcat(filename, ".funny_file_");
        strcat(filename, itoa(i % 10 + 1, command, 10));
        strcat(filename, ".txt");

        pid = fork();

        if (pid == 0) {
            // Child process creates and writes to the file
            FILE *fp = fopen(filename, "w");
            if (fp == NULL) {
                perror("Error opening file");
                exit(EXIT_FAILURE);
            }

            fprintf(fp, "File %s created by the Funny File Renamer!\n", filename);
            fclose(fp);
            exit(EXIT_SUCCESS);
        } else if (pid > 0) {
            // Parent process waits for the child to finish
            wait(NULL);
        } else {
            perror("Error forking process");
            exit(EXIT_FAILURE);
        }
    }

    printf("Files created successfully! Have a nice day!\n");

    return EXIT_SUCCESS;
}

// Converts an integer to a string
void itoa(int num, char *str, int base) {
    int i = 0, sign = 1;

    if (num == 0) {
        str[i++] = '0';
        str[i] = '\0';
        return;
    }

    if (num < 0 && base == 10) {
        sign = -1;
        num = -num;
    }

    while (num > 0) {
        int rem = num % base;
        str[i++] = (rem > 9) ? rem - 10 + 'a' : rem + '0';
        num /= base;
    }

    if (sign == -1)
        str[i++] = '-';

    str[i] = '\0';

    for (int j = 0; j < i / 2; j++) {
        char temp = str[j];
        str[j] = str[i - j - 1];
        str[i - j - 1] = temp;
    }
}