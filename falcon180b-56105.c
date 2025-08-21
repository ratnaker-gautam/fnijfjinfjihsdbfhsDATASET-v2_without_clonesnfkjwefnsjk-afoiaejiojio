//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUF_SIZE 1024

// Function to compare two files
int compare_files(char *file1, char *file2) {
    FILE *fp1, *fp2;
    char buf1[BUF_SIZE], buf2[BUF_SIZE];
    int cmp = 0;

    fp1 = fopen(file1, "r");
    fp2 = fopen(file2, "r");

    if (fp1 == NULL || fp2 == NULL) {
        if (fp1!= NULL)
            fclose(fp1);
        if (fp2!= NULL)
            fclose(fp2);
        return -1;
    }

    while (fread(buf1, 1, BUF_SIZE, fp1) > 0 && fread(buf2, 1, BUF_SIZE, fp2) > 0) {
        if (memcmp(buf1, buf2, BUF_SIZE)!= 0) {
            cmp = 1;
            break;
        }
    }

    fclose(fp1);
    fclose(fp2);

    return cmp;
}

// Function to synchronize two files
void sync_files(char *file1, char *file2) {
    FILE *fp1, *fp2;
    char buf[BUF_SIZE];
    int len;

    fp1 = fopen(file1, "r");
    fp2 = fopen(file2, "w");

    if (fp1 == NULL || fp2 == NULL) {
        if (fp1!= NULL)
            fclose(fp1);
        if (fp2!= NULL)
            fclose(fp2);
        return;
    }

    while ((len = fread(buf, 1, BUF_SIZE, fp1)) > 0) {
        fwrite(buf, 1, len, fp2);
    }

    fclose(fp1);
    fclose(fp2);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s file1 file2\n", argv[0]);
        return 1;
    }

    int cmp = compare_files(argv[1], argv[2]);

    if (cmp == 0) {
        printf("Files are synchronized.\n");
    } else {
        sync_files(argv[1], argv[2]);
        printf("Files synchronized.\n");
    }

    return 0;
}