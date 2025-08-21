//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_LINE_LENGTH 1024

/**
 * A function to read a line from the standard input.
 * @param buffer The buffer to store the read line.
 * @param size The maximum size of the buffer.
 * @return The number of characters read, or -1 on error.
 */
int read_line(char *buffer, int size)
{
    int bytes_read = 0;
    char *ptr = buffer;

    while (bytes_read < size - 1) {
        char ch = getchar();
        if (ch == '\n' || ch == EOF) {
            *ptr = '\0';
            break;
        } else if (ch == '\r') {
            // Ignore carriage return on non-Windows systems.
            continue;
        } else if (ch == '\0') {
            // Ignore null characters.
            continue;
        } else {
            *ptr++ = ch;
            bytes_read++;
        }
    }

    return bytes_read;
}

/**
 * A function to reverse the order of characters in a string.
 * @param str The string to reverse.
 * @param size The size of the string.
 * @return The reversed string.
 */
char *reverse_string(char *str, int size)
{
    char *ptr1 = str;
    char *ptr2 = str + size - 1;

    while (ptr1 < ptr2) {
        char ch = *ptr1;
        *ptr1++ = *ptr2;
        *ptr2-- = ch;
    }

    return str;
}

/**
 * A function to print an error message and exit the program.
 * @param message The error message to print.
 */
void error(char *message)
{
    perror(message);
    exit(1);
}

int main(int argc, char *argv[])
{
    if (argc!= 2) {
        error("Usage: reverse <filename>");
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        error("fopen");
    }

    char buffer[MAX_LINE_LENGTH];
    int bytes_read;

    while ((bytes_read = read_line(buffer, MAX_LINE_LENGTH)) > 0) {
        buffer[bytes_read] = '\0';
        char *reversed_buffer = reverse_string(buffer, bytes_read);
        printf("%s\n", reversed_buffer);
    }

    if (bytes_read == -1) {
        error("read_line");
    }

    fclose(file);
    return 0;
}