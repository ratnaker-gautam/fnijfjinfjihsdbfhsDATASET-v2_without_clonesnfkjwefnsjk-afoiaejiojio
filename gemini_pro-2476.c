//GEMINI-pro DATASET v1.0 Category: File handling ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATAPORT "cyberverse.dat"

void neonWrite(FILE *fp, char *msg) {
    fprintf(fp, "\x1b[38;5;198m%s\x1b[0m\n", msg);
}

void neonRead(FILE *fp) {
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("\x1b[38;5;39m%s\x1b[0m", buffer);
    }
}

int main() {
    FILE *fp;
    char *buf;
    int size;

    // Opening the dat port
    fp = fopen(DATAPORT, "w+");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Write some neon text
    neonWrite(fp, "Greetings from the Cyberverse.");
    neonWrite(fp, "Data is flowing through the matrix...");

    // Seek to the beginning and read back
    fseek(fp, 0, SEEK_SET);
    neonRead(fp);

    // Fetch some data from the buffer
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    buf = malloc(size + 1);
    fseek(fp, 0, SEEK_SET);
    fread(buf, 1, size, fp);
    buf[size] = '\0';
    printf("%s\n", buf);

    // Close the dat port
    fclose(fp);

    return EXIT_SUCCESS;
}