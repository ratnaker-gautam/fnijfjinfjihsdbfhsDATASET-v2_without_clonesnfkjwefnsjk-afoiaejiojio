//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: active
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>
#include<sys/stat.h>
#include<fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESSES 50
#define PROCESS_TABLE_SIZE (MAX_PROCESSES*sizeof(struct Process))

struct Process{
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
};

void add_process(struct Process *process_table, int size, int pid, char *command){
    int i;
    for(i=0; i<size; i++){
        if(process_table[i].pid == 0){
            strncpy(process_table[i].command, command, MAX_COMMAND_LENGTH-1);
            process_table[i].command[MAX_COMMAND_LENGTH-1] = '\0';
            process_table[i].pid = pid;
            process_table[i].status = 0;
            return;
        }
    }
}

void print_processes(struct Process *process_table, int size){
    int i;
    for(i=0; i<size; i++){
        if(process_table[i].pid!= 0){
            printf("%d: %s\n", process_table[i].pid, process_table[i].command);
        }
    }
}

int main(){
    struct Process process_table[MAX_PROCESSES];
    int process_table_size = PROCESS_TABLE_SIZE;
    int fd;
    char buffer[MAX_COMMAND_LENGTH];
    char *token;
    int i;

    fd = open("/proc/self/cmdline", O_RDONLY);
    if(fd == -1){
        printf("Error: Failed to open /proc/self/cmdline\n");
        exit(1);
    }

    read(fd, buffer, MAX_COMMAND_LENGTH);
    close(fd);

    token = strtok(buffer, "\0");
    add_process(process_table, process_table_size, getpid(), token);

    for(i=1; i<process_table_size; i++){
        sprintf(buffer, "/proc/%d/cmdline", i);
        fd = open(buffer, O_RDONLY);
        if(fd == -1){
            continue;
        }

        read(fd, buffer, MAX_COMMAND_LENGTH);
        close(fd);

        token = strtok(buffer, "\0");
        add_process(process_table, process_table_size, i, token);
    }

    printf("Active processes:\n");
    print_processes(process_table, process_table_size);

    return 0;
}