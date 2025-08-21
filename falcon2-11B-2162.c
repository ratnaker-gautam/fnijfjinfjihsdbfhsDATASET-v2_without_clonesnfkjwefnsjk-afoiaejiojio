//Falcon2-11B DATASET v1.0 Category: File Synchronizer ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1024

int main() {
    char file1[MAX_FILE_SIZE];
    char file2[MAX_FILE_SIZE];
    FILE *fp1, *fp2;

    printf("Enter the path of file1: ");
    fgets(file1, MAX_FILE_SIZE, stdin);

    printf("Enter the path of file2: ");
    fgets(file2, MAX_FILE_SIZE, stdin);

    fp1 = fopen(file1, "r");
    if (fp1 == NULL) {
        printf("Error opening file1.\n");
        return 1;
    }

    fp2 = fopen(file2, "r");
    if (fp2 == NULL) {
        printf("Error opening file2.\n");
        fclose(fp1);
        return 1;
    }

    int content_length = 0;
    char content[MAX_FILE_SIZE];
    while (fgets(content, MAX_FILE_SIZE, fp1)!= NULL) {
        content_length++;
    }

    if (content_length!= fseek(fp2, 0, SEEK_END)) {
        printf("Error seeking in file2.\n");
        fclose(fp1);
        fclose(fp2);
        return 1;
    }

    while (fgets(content, MAX_FILE_SIZE, fp2)!= NULL) {
        content_length++;
    }

    if (content_length!= fseek(fp2, 0, SEEK_END)) {
        printf("Error seeking in file2.\n");
        fclose(fp1);
        fclose(fp2);
        return 1;
    }

    if (content_length!= ftell(fp2)) {
        printf("Error getting file length.\n");
        fclose(fp1);
        fclose(fp2);
        return 1;
    }

    if (fseek(fp2, 0, SEEK_SET)!= 0) {
        printf("Error seeking in file2.\n");
        fclose(fp1);
        fclose(fp2);
        return 1;
    }

    while (fgets(content, MAX_FILE_SIZE, fp1)!= NULL) {
        if (fputs(content, fp2) == EOF) {
            printf("Error writing to file2.\n");
            fclose(fp1);
            fclose(fp2);
            return 1;
        }
    }

    fclose(fp1);
    fclose(fp2);

    printf("File1 and File2 are synchronized.\n");

    return 0;
}