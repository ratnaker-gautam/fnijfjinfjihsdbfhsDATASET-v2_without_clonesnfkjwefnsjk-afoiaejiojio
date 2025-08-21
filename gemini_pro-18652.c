//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

// simulated disk blocks
#define DISK_SIZE 1024
char disk[DISK_SIZE][1024];

// simulated file system metadata
typedef struct {
    char name[128];
    int size;
    int blocks[128];
} file_t;

// simulated file system
file_t files[1024];
int num_files = 0;

// simulated file system operations
void create_file(char *name, int size) {
    if (num_files >= 1024) {
        printf("Error: File system is full.\n");
        return;
    }

    // find an empty slot in the file system
    int i;
    for (i = 0; i < 1024; i++) {
        if (files[i].size == 0) {
            break;
        }
    }

    // create the file
    strcpy(files[i].name, name);
    files[i].size = size;

    // allocate disk blocks for the file
    int j;
    for (j = 0; j < size; j++) {
        int block = rand() % DISK_SIZE;
        while (disk[block][0] != '\0') {
            block = rand() % DISK_SIZE;
        }
        files[i].blocks[j] = block;
        disk[block][0] = '1';
    }

    num_files++;
}

void delete_file(char *name) {
    // find the file in the file system
    int i;
    for (i = 0; i < 1024; i++) {
        if (strcmp(files[i].name, name) == 0) {
            break;
        }
    }

    // if the file was found, delete it
    if (i < 1024) {
        files[i].size = 0;
        for (int j = 0; j < files[i].size; j++) {
            disk[files[i].blocks[j]][0] = '\0';
        }
        num_files--;
    } else {
        printf("Error: File not found.\n");
    }
}

void read_file(char *name, int offset, int size) {
    // find the file in the file system
    int i;
    for (i = 0; i < 1024; i++) {
        if (strcmp(files[i].name, name) == 0) {
            break;
        }
    }

    // if the file was found, read it
    if (i < 1024) {
        for (int j = offset; j < offset + size; j++) {
            printf("%c", disk[files[i].blocks[j]][1]);
        }
    } else {
        printf("Error: File not found.\n");
    }
}

void write_file(char *name, int offset, int size, char *data) {
    // find the file in the file system
    int i;
    for (i = 0; i < 1024; i++) {
        if (strcmp(files[i].name, name) == 0) {
            break;
        }
    }

    // if the file was found, write to it
    if (i < 1024) {
        for (int j = offset; j < offset + size; j++) {
            disk[files[i].blocks[j]][1] = data[j];
        }
    } else {
        printf("Error: File not found.\n");
    }
}

// simulated file system server
void *server(void *arg) {
    char *command = (char *)arg;

    // parse the command
    char *tokens[4];
    int num_tokens = 0;
    char *token = strtok(command, " ");
    while (token != NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }

    // execute the command
    if (strcmp(tokens[0], "create") == 0) {
        create_file(tokens[1], atoi(tokens[2]));
    } else if (strcmp(tokens[0], "delete") == 0) {
        delete_file(tokens[1]);
    } else if (strcmp(tokens[0], "read") == 0) {
        read_file(tokens[1], atoi(tokens[2]), atoi(tokens[3]));
    } else if (strcmp(tokens[0], "write") == 0) {
        write_file(tokens[1], atoi(tokens[2]), atoi(tokens[3]), tokens[4]);
    } else {
        printf("Error: Unknown command.\n");
    }

    return NULL;
}

int main() {
    // initialize the file system
    srand(time(NULL));
    for (int i = 0; i < DISK_SIZE; i++) {
        for (int j = 0; j < 1024; j++) {
            disk[i][j] = '\0';
        }
    }

    // create a simulated file system server
    pthread_t server_thread;
    pthread_create(&server_thread, NULL, server, NULL);

    // wait for the server thread to finish
    pthread_join(server_thread, NULL);

    return 0;
}