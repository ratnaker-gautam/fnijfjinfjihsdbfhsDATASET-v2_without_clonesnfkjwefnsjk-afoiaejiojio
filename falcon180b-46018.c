//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: brave
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_FILE_NAME_LEN 20
#define MAX_FILE_SIZE 1000
#define MAX_NUM_FILES 100

typedef struct FileEntry{
    char fileName[MAX_FILE_NAME_LEN];
    int fileSize;
    int isUsed;
}FileEntry;

FileEntry fileSystem[MAX_NUM_FILES];

void initFileSystem(){
    for(int i=0;i<MAX_NUM_FILES;i++){
        strcpy(fileSystem[i].fileName,"");
        fileSystem[i].fileSize=0;
        fileSystem[i].isUsed=0;
    }
}

int getFreeSlot(){
    for(int i=0;i<MAX_NUM_FILES;i++){
        if(!fileSystem[i].isUsed){
            return i;
        }
    }
    return -1; //no free slots available
}

int getFileEntry(char* fileName){
    for(int i=0;i<MAX_NUM_FILES;i++){
        if(strcmp(fileSystem[i].fileName,fileName)==0){
            return i;
        }
    }
    return -1; //file not found
}

void createFile(char* fileName,int fileSize){
    int slot=getFreeSlot();
    if(slot!=-1){
        strcpy(fileSystem[slot].fileName,fileName);
        fileSystem[slot].fileSize=fileSize;
        fileSystem[slot].isUsed=1;
    }
    else{
        printf("No free slots available\n");
    }
}

void deleteFile(char* fileName){
    int slot=getFileEntry(fileName);
    if(slot!=-1){
        fileSystem[slot].isUsed=0;
    }
    else{
        printf("File not found\n");
    }
}

void displayFileSystem(){
    printf("File System:\n");
    for(int i=0;i<MAX_NUM_FILES;i++){
        if(fileSystem[i].isUsed){
            printf("%s %d\n",fileSystem[i].fileName,fileSystem[i].fileSize);
        }
    }
}

int main(){
    initFileSystem();
    createFile("test.txt",50);
    createFile("test2.txt",100);
    displayFileSystem();
    deleteFile("test.txt");
    displayFileSystem();
    return 0;
}