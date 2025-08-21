//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define FILE_NAME "shocked.txt"
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    FILE *file_ptr;
    char buffer[BUFFER_SIZE];
    int ch;

    if ((file_ptr = fopen(FILE_NAME, "r")) == NULL) {
        printf("File %s not found! O_o\n", FILE_NAME);
        exit(1);
    }

    printf("Reading file %s: O_O\n", FILE_NAME);

    while ((ch = fgetc(file_ptr)) != EOF) {
        printf("Read character: %c\n", ch);
        fputc(ch, stdout); // echoing character to console
        fwrite(&ch, sizeof(char), 1, stdout); // writing character to console again
    }

    fclose(file_ptr);

    printf("File %s has been read: O_O\n", FILE_NAME);

    // Rewriting the file with shocking messages
    if ((file_ptr = fopen(FILE_NAME, "w")) == NULL) {
        printf("Failed to open file %s for writing: O_O\n", FILE_NAME);
        exit(1);
    }

    // Writing random shocking messages
    char *shocking_messages[5] = {"OMG!", "Wow!", "No way!", "You're kidding me!", "Are you serious?"};

    for (int i = 0; i < 5; i++) {
        fprintf(file_ptr, "%s\n", shocking_messages[i]);
        printf("Wrote message: %s\n", shocking_messages[i]);
        sleep(1); // Adding a small delay to make it look more shocking
    }

    fclose(file_ptr);
    printf("File %s has been shockingly modified: O_O\n", FILE_NAME);

    return 0;
}