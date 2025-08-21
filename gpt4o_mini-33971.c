//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <dirent.h>

#define MAX_FILES 10
#define FILENAME_SIZE 50

typedef struct {
    char name[FILENAME_SIZE];
    char content[256];
    int exists;
} File;

File filesystem[MAX_FILES];
pthread_mutex_t file_mutex;

void* create_file(void* arg) {
    char* filename = (char*)arg;
    pthread_mutex_lock(&file_mutex);
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (!filesystem[i].exists) {
            strcpy(filesystem[i].name, filename);
            strcpy(filesystem[i].content, "This is a new file.");
            filesystem[i].exists = 1;
            printf("File '%s' created.\n", filename);
            break;
        }
    }
    
    pthread_mutex_unlock(&file_mutex);
    return NULL;
}

void* read_file(void* arg) {
    char* filename = (char*)arg;
    pthread_mutex_lock(&file_mutex);
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (filesystem[i].exists && strcmp(filesystem[i].name, filename) == 0) {
            printf("Reading file '%s': %s\n", filename, filesystem[i].content);
            break;
        }
    }
    
    pthread_mutex_unlock(&file_mutex);
    return NULL;
}

void* write_file(void* arg) {
    char* input = (char*)arg;
    char* filename = strtok(input, ":");
    char* new_content = strtok(NULL, ":");
    
    pthread_mutex_lock(&file_mutex);
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (filesystem[i].exists && strcmp(filesystem[i].name, filename) == 0) {
            strcpy(filesystem[i].content, new_content);
            printf("File '%s' written with new content.\n", filename);
            break;
        }
    }
    
    pthread_mutex_unlock(&file_mutex);
    return NULL;
}

void* delete_file(void* arg) {
    char* filename = (char*)arg;
    pthread_mutex_lock(&file_mutex);
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (filesystem[i].exists && strcmp(filesystem[i].name, filename) == 0) {
            filesystem[i].exists = 0;
            printf("File '%s' deleted.\n", filename);
            break;
        }
    }
    
    pthread_mutex_unlock(&file_mutex);
    return NULL;
}

int main() {
    pthread_t threads[20];
    char* commands[] = {
        "create:fileA.txt",
        "create:fileB.txt",
        "create:fileC.txt",
        "read:fileA.txt",
        "write:fileA.txt:Content for file A",
        "read:fileA.txt",
        "delete:fileB.txt",
        "read:fileB.txt",
        "write:fileC.txt:Content for file C",
        "read:fileC.txt",
        "delete:fileA.txt",
        "read:fileA.txt",
        "delete:fileC.txt"
    };

    pthread_mutex_init(&file_mutex, NULL);
    memset(filesystem, 0, sizeof(filesystem));

    for (int i = 0; i < 20; i++) {
        char* command = commands[i];
        char* action = strtok(command, ":");
        
        if (strcmp(action, "create") == 0) {
            char* filename = strtok(NULL, ":");
            pthread_create(&threads[i], NULL, create_file, (void*)filename);
        } else if (strcmp(action, "read") == 0) {
            char* filename = strtok(NULL, ":");
            pthread_create(&threads[i], NULL, read_file, (void*)filename);
        } else if (strcmp(action, "write") == 0) {
            char* input = strtok(NULL, ":");
            pthread_create(&threads[i], NULL, write_file, (void*)input);
        } else if (strcmp(action, "delete") == 0) {
            char* filename = strtok(NULL, ":");
            pthread_create(&threads[i], NULL, delete_file, (void*)filename);
        }
        
        usleep(100000); // Sleep to simulate asynchronous behavior
    }

    for (int i = 0; i < 20; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&file_mutex);
    return 0;
}