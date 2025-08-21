//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int i, j, k, l, m, n, o, p;
    char str[100];
    char *arr[10];
    char temp[100];

    // Check command line arguments
    if (argc != 12) {
        printf("Usage: %s <file1> <file2> <file3> <file4> <file5> <file6> <file7> <file8> <file9> <file10>\n", argv[0]);
        return 1;
    }

    // Open files and read their contents into strings
    int fd[10];
    for (i = 0; i < 10; i++) {
        fd[i] = open(argv[i + 1], O_RDONLY);
        if (fd[i] < 0) {
            perror("Error opening file");
            return 1;
        }

        ssize_t bytesRead;
        bytesRead = read(fd[i], str, 100);
        if (bytesRead < 0) {
            perror("Error reading file");
            return 1;
        }
        str[bytesRead] = '\0'; // Null terminate string

        close(fd[i]);
    }

    // Split strings into words and store in array
    for (i = 0; i < 10; i++) {
        arr[i] = strtok(str, " ");
        if (arr[i] == NULL) {
            arr[i] = "";
        }
    }

    // Sort array using bubble sort algorithm
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10 - i - 1; j++) {
            if (strlen(arr[j]) > strlen(arr[j + 1])) {
                strcpy(temp, arr[j]);
                strcpy(arr[j], arr[j + 1]);
                strcpy(arr[j + 1], temp);
            }
        }
    }

    // Print sorted array elements
    for (i = 0; i < 10; i++) {
        printf("%s\n", arr[i]);
    }

    return 0;
}