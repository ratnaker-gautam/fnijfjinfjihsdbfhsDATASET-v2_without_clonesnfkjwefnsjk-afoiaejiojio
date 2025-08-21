//MISTRAL-7B DATASET v1.0 Category: Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define SIZE 256
#define OFFSET 10

int main(int argc, char *argv[]) {
    char str[SIZE];
    char *filepath = argv[1];
    int fd;

    if ((fd = open(filepath, O_RDONLY)) < 0) {
        perror("Error opening file");
        return 1;
    }

    read(fd, str, SIZE - 1);
    close(fd);

    printf("Content of file:\n%s\n", str);

    // Find the substring starting from OFFSET index
    char *substr = strchr(str, OFFSET);
    if (substr == NULL) {
        printf("Substring not found!\n");
        return 1;
    }

    // Copy the substring to a new buffer
    char substring[SIZE];
    strncpy(substring, substr, SIZE - OFFSET);
    substring[SIZE - OFFSET] = '\0';

    printf("Substring:\n%s\n", substring);

    // Reverse the substring
    int i = 0;
    int j = strlen(substring) - 1;

    while (i < strlen(substring) / 2) {
        char temp = substring[i];
        substring[i] = substring[j];
        substring[j] = temp;
        i++;
        j--;
    }

    printf("Reversed substring:\n%s\n", substring);

    // Write the reversed substring to a new file
    char outfile[SIZE];
    strcpy(outfile, "output.txt");

    if ((fd = open(outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644)) < 0) {
        perror("Error creating output file");
        return 1;
    }

    write(fd, substring, strlen(substring));
    close(fd);

    printf("Reversed substring written to output.txt\n");

    return 0;
}