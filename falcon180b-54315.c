//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int id;
    int size;
    char name[20];
} File;

void generate_random_files(File *files, int num_files) {
    srand(time(NULL));

    for(int i=0; i<num_files; i++) {
        files[i].id = rand() % MAX_SIZE;
        files[i].size = rand() % MAX_SIZE;
        sprintf(files[i].name, "file_%d.txt", i);
    }
}

void sort_files_by_size(File *files, int num_files) {
    for(int i=0; i<num_files-1; i++) {
        for(int j=i+1; j<num_files; j++) {
            if(files[i].size > files[j].size) {
                File temp = files[i];
                files[i] = files[j];
                files[j] = temp;
            }
        }
    }
}

void print_files(File *files, int num_files) {
    for(int i=0; i<num_files; i++) {
        printf("%d %d %s\n", files[i].id, files[i].size, files[i].name);
    }
}

int main() {
    File files[MAX_SIZE];
    int num_files = rand() % MAX_SIZE + 1;

    generate_random_files(files, num_files);
    sort_files_by_size(files, num_files);
    print_files(files, num_files);

    return 0;
}