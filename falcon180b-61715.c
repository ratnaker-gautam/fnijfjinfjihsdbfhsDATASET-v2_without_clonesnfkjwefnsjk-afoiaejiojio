//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: beginner-friendly
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_FILES 50

typedef struct{
    char name[50];
    char path[100];
    int size;
    int modified;
}file;

file backup[MAX_FILES];
int num_files=0;

void add_file(char* name, char* path, int size, int modified){
    strcpy(backup[num_files].name, name);
    strcpy(backup[num_files].path, path);
    backup[num_files].size=size;
    backup[num_files].modified=modified;
    num_files++;
}

void display_files(){
    int i;
    for(i=0; i<num_files; i++){
        printf("%s %s %d %d\n", backup[i].name, backup[i].path, backup[i].size, backup[i].modified);
    }
}

void backup_files(){
    int i;
    for(i=0; i<num_files; i++){
        FILE* f;
        f=fopen(backup[i].path, "rb");
        if(f!=NULL){
            char buffer[backup[i].size];
            fread(buffer, 1, backup[i].size, f);
            fclose(f);
        }
    }
}

void restore_files(){
    int i;
    for(i=0; i<num_files; i++){
        FILE* f;
        f=fopen(backup[i].path, "wb");
        if(f!=NULL){
            fwrite(backup[i].path, 1, backup[i].size, f);
            fclose(f);
        }
    }
}

int main(){
    int choice;
    while(1){
        printf("\n1. Add a file to backup\n2. Display backup files\n3. Backup files\n4. Restore files\n5. Exit\n");
        scanf("%d", &choice);
        switch(choice){
            case 1:
                char name[50];
                char path[100];
                int size, modified;
                printf("Enter file name: ");
                scanf("%s", name);
                printf("Enter file path: ");
                scanf("%s", path);
                printf("Enter file size: ");
                scanf("%d", &size);
                printf("Enter modified time (in seconds since 1970): ");
                scanf("%d", &modified);
                add_file(name, path, size, modified);
                break;
            case 2:
                display_files();
                break;
            case 3:
                backup_files();
                break;
            case 4:
                restore_files();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}