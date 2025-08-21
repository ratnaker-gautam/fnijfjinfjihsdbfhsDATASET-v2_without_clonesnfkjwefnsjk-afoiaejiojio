//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: shocked
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_FILES 100
#define MAX_FNAME 20
#define MAX_FEXT 5
#define MAX_FSIZE 100

typedef struct file_t{
    char name[MAX_FNAME];
    char ext[MAX_FEXT];
    int size;
}file_t;

typedef struct directory_t{
    char name[MAX_FNAME];
    struct file_t files[MAX_FILES];
    int num_files;
}directory_t;

void create_file(file_t* file, char* name, char* ext, int size){
    strcpy(file->name, name);
    strcpy(file->ext, ext);
    file->size = size;
}

void create_directory(directory_t* dir, char* name){
    strcpy(dir->name, name);
    dir->num_files = 0;
}

void add_file_to_directory(directory_t* dir, file_t* file){
    dir->files[dir->num_files++] = *file;
}

void ls(directory_t* dir){
    printf("Directory: %s\n", dir->name);
    printf("Files:\n");
    for(int i=0; i<dir->num_files; i++){
        printf("%s.%s (%d bytes)\n", dir->files[i].name, dir->files[i].ext, dir->files[i].size);
    }
}

int main(){
    directory_t root;
    create_directory(&root, "root");

    file_t file1;
    create_file(&file1, "test", "txt", 10);
    add_file_to_directory(&root, &file1);

    file_t file2;
    create_file(&file2, "test2", "txt", 20);
    add_file_to_directory(&root, &file2);

    ls(&root);

    return 0;
}