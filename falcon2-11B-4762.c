//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char filename[100];
    char content[1000];
} file_t;

int main() {
    file_t file1, file2;
    
    // Create two files
    strcpy(file1.filename, "file1.txt");
    strcpy(file2.filename, "file2.txt");
    
    file1.content[0] = 'a';
    file1.content[1] = 'b';
    file1.content[2] = 'c';
    file1.content[3] = '\0';
    
    file2.content[0] = 'd';
    file2.content[1] = 'e';
    file2.content[2] = 'f';
    file2.content[3] = '\0';
    
    // Write files to disk
    FILE *fp1, *fp2;
    fp1 = fopen(file1.filename, "w");
    fwrite(file1.content, 1, strlen(file1.content), fp1);
    fclose(fp1);
    
    fp2 = fopen(file2.filename, "w");
    fwrite(file2.content, 1, strlen(file2.content), fp2);
    fclose(fp2);
    
    // Read files from disk
    fp1 = fopen(file1.filename, "r");
    fread(file1.content, 1, sizeof(file1.content), fp1);
    fclose(fp1);
    
    fp2 = fopen(file2.filename, "r");
    fread(file2.content, 1, sizeof(file2.content), fp2);
    fclose(fp2);
    
    // Delete files from disk
    remove(file1.filename);
    remove(file2.filename);
    
    return 0;
}