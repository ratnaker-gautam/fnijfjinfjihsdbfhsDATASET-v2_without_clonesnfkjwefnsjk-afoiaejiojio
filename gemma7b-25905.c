//Gemma-7B DATASET v1.0 Category: File handling ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    FILE *fp;
    char *buf;
    int size = 0;

    fp = fopen("my_file.txt", "r");
    if (fp == NULL) {
        return EXIT_FAILURE;
    }

    buf = malloc(1);
    if (buf == NULL) {
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Read file size
    size = fread(buf, 1, 1, fp);
    if (size == 0) {
        fclose(fp);
        free(buf);
        return EXIT_FAILURE;
    }

    // Reallocate buffer
    buf = realloc(buf, size);
    if (buf == NULL) {
        fclose(fp);
        free(buf);
        return EXIT_FAILURE;
    }

    // Read file contents
    size = fread(buf, 1, size, fp);
    if (size == 0) {
        fclose(fp);
        free(buf);
        return EXIT_FAILURE;
    }

    // Close file
    fclose(fp);

    // Print file contents
    printf("%s", buf);

    // Free memory
    free(buf);

    return EXIT_SUCCESS;
}