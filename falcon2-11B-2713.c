//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LINE_LENGTH 100
#define MAX_FILES 10

typedef struct {
    char* filename;
    char* content;
} File;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <directory>\n", argv[0]);
        return 1;
    }
    
    char* directory = argv[1];
    int num_files = 0;
    int num_lines = 0;
    int num_words = 0;
    
    File files[MAX_FILES];
    int num_files_read = 0;
    
    FILE* fp;
    char line[MAX_LINE_LENGTH];
    char* word;
    
    for (int i = 0; i < MAX_FILES; i++) {
        files[i].filename = NULL;
        files[i].content = NULL;
    }
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (num_files_read >= MAX_FILES) {
            printf("Too many files, only reading %d files.\n", MAX_FILES);
            break;
        }
        
        printf("Reading file %d of %d...\n", i + 1, MAX_FILES);
        
        fp = fopen(directory, "r");
        if (fp == NULL) {
            perror("fopen");
            return 1;
        }
        
        while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
            num_lines++;
            
            word = strtok(line, " \t\n");
            while (word!= NULL) {
                num_words++;
                word = strtok(NULL, " \t\n");
            }
        }
        
        fclose(fp);
        
        files[num_files_read].filename = malloc(strlen(directory) + 1);
        strcpy(files[num_files_read].filename, directory);
        files[num_files_read].content = malloc(num_lines * sizeof(char));
        memset(files[num_files_read].content, 0, num_lines * sizeof(char));
        num_files_read++;
    }
    
    for (int i = 0; i < num_files_read; i++) {
        printf("Filename: %s\n", files[i].filename);
        printf("Number of lines: %d\n", num_lines);
        printf("Number of words: %d\n", num_words);
        printf("------------------------\n");
    }
    
    free(files[0].filename);
    for (int i = 0; i < num_files_read; i++) {
        free(files[i].content);
        free(files[i].filename);
    }
    
    return 0;
}