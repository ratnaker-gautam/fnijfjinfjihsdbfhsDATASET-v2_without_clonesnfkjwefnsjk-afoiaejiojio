//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 100
#define FILENAME "test.txt"

int main(void)
{
    FILE *fp;
    char str[MAX_LINE_SIZE];
    char *data = "This is a test data.";

    fp = fopen(FILENAME, "w");
    if (fp == NULL) {
        fprintf(stderr, "Could not open file %s.\n", FILENAME);
        return 1;
    }

    fprintf(fp, "%s\n", data);
    fclose(fp);

    fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        fprintf(stderr, "Could not open file %s.\n", FILENAME);
        return 1;
    }

    fgets(str, MAX_LINE_SIZE, fp);
    printf("Read from file: %s\n", str);
    fclose(fp);

    fp = fopen(FILENAME, "a");
    if (fp == NULL) {
        fprintf(stderr, "Could not open file %s.\n", FILENAME);
        return 1;
    }

    fprintf(fp, "Appended data: %s\n", data);
    fclose(fp);

    fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        fprintf(stderr, "Could not open file %s.\n", FILENAME);
        return 1;
    }

    fgets(str, MAX_LINE_SIZE, fp);
    printf("Read from file: %s\n", str);
    fgets(str, MAX_LINE_SIZE, fp);
    printf("Read from file: %s\n", str);
    fclose(fp);

    fp = fopen(FILENAME, "w");
    if (fp == NULL) {
        fprintf(stderr, "Could not open file %s.\n", FILENAME);
        return 1;
    }

    fputs("Writing a string using fputs()...\n", fp);
    fclose(fp);

    fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        fprintf(stderr, "Could not open file %s.\n", FILENAME);
        return 1;
    }

    fgets(str, MAX_LINE_SIZE, fp);
    printf("Read from file: %s\n", str);
    fclose(fp);

    return 0;
}