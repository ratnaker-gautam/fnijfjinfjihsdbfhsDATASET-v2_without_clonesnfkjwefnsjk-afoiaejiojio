//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: ultraprecise
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/types.h>
#include<sys/statvfs.h>
#include<unistd.h>
#include<fcntl.h>

#define BUF_SIZE 1024

struct proc_info{
    int pid;
    char name[256];
    int ram_usage;
};

void get_proc_info(int pid, char* name, int* ram_usage){
    char path[20];
    sprintf(path, "/proc/%d/statm", pid);
    FILE* fp = fopen(path, "r");
    if(fp == NULL){
        printf("Error: Process not found\n");
        exit(1);
    }
    fscanf(fp, "%*d %*d %*d %*d %*d %d", ram_usage);
    fclose(fp);
    strcpy(name, "");
    sprintf(path, "/proc/%d/cmdline", pid);
    fp = fopen(path, "r");
    if(fp!= NULL){
        fgets(name, 256, fp);
        fclose(fp);
        name[strcspn(name, "\n")] = '\0';
    }
}

void print_proc_info(struct proc_info* proc_info, int num_procs){
    printf("Process ID\tProcess Name\tRAM Usage (KB)\n");
    for(int i=0; i<num_procs; i++){
        printf("%d\t%s\t\t%d\n", proc_info[i].pid, proc_info[i].name, proc_info[i].ram_usage);
    }
}

int main(){
    int num_procs = 0;
    struct proc_info proc_info[100];

    char line[BUF_SIZE];
    FILE* fp = fopen("/proc/self/status", "r");
    if(fp == NULL){
        printf("Error: Unable to open /proc/self/status\n");
        exit(1);
    }
    while(fgets(line, BUF_SIZE, fp)!= NULL){
        if(strstr(line, "VmSize:")!= NULL){
            char* token = strtok(line, " ");
            while(token!= NULL){
                if(strcmp(token, "kB") == 0){
                    num_procs++;
                    get_proc_info(getpid(), proc_info[num_procs-1].name, &proc_info[num_procs-1].ram_usage);
                }
                token = strtok(NULL, " ");
            }
        }
    }
    fclose(fp);

    print_proc_info(proc_info, num_procs);

    return 0;
}