//GEMINI-pro DATASET v1.0 Category: File handling ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PARANOIA_LEVEL 10

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp;

    // Open the file in read mode.
    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Read the file contents into a buffer.
    char buf[BUFSIZ];
    int len = fread(buf, 1, BUFSIZ, fp);
    if (len < 0) {
        perror("fread");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Close the file.
    fclose(fp);

    // Check if the file was closed successfully.
    if (ferror(fp)) {
        perror("fclose");
        return EXIT_FAILURE;
    }

    // Check if the buffer contains any unexpected characters.
    for (int i = 0; i < len; i++) {
        if (buf[i] < 32 || buf[i] > 126) {
            fprintf(stderr, "Unexpected character '%c' found in file.\n", buf[i]);
            return EXIT_FAILURE;
        }
    }

    // Display the file contents.
    printf("%s", buf);

    return EXIT_SUCCESS;
}