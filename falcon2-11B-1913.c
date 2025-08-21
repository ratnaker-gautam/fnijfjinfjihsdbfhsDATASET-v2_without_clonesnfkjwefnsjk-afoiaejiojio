//Falcon2-11B DATASET v1.0 Category: File Synchronizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void sync_files(const char *path1, const char *path2) {
    FILE *fp1, *fp2;
    char c1, c2;

    fp1 = fopen(path1, "r");
    if (fp1 == NULL) {
        fprintf(stderr, "Error opening file %s\n", path1);
        return;
    }

    fp2 = fopen(path2, "r");
    if (fp2 == NULL) {
        fprintf(stderr, "Error opening file %s\n", path2);
        fclose(fp1);
        return;
    }

    fseek(fp1, 0, SEEK_END);
    fseek(fp2, 0, SEEK_END);

    int len1 = ftell(fp1);
    int len2 = ftell(fp2);

    if (len1!= len2) {
        fprintf(stderr, "Files have different lengths\n");
        fclose(fp1);
        fclose(fp2);
        return;
    }

    fseek(fp1, 0, SEEK_SET);
    fseek(fp2, 0, SEEK_SET);

    while (fread(&c1, sizeof(char), 1, fp1) == 1) {
        if (fread(&c2, sizeof(char), 1, fp2) == 1) {
            if (c1!= c2) {
                fprintf(stderr, "Files are not synchronized\n");
                fclose(fp1);
                fclose(fp2);
                return;
            }
        } else {
            fprintf(stderr, "Files are not synchronized\n");
            fclose(fp1);
            fclose(fp2);
            return;
        }
    }

    if (c1 == c2) {
        printf("The files are synchronized.\n");
    } else {
        printf("The files are not synchronized.\n");
    }

    fclose(fp1);
    fclose(fp2);
}

int main() {
    sync_files("romo.c", "jul.c");
    return 0;
}