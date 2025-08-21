//Gemma-7B DATASET v1.0 Category: CPU usage monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_PROC_NUM 1024

typedef struct proc_info {
    char name[256];
    int pid;
    long unsigned int user_time;
    long unsigned int sys_time;
    long unsigned int total_time;
} proc_info_t;

proc_info_t gProcInfo[MAX_PROC_NUM];

void calculateProcUsage(void) {
    FILE *fp;
    char buff[1024];
    char *line;
    int i = 0;

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        return;
    }

    while ((line = fgets(buff, 1024, fp)) != NULL) {
        char *proc_name = strchr(line, " ");
        int pid = atoi(proc_name);

        for (i = 0; i < MAX_PROC_NUM; i++) {
            if (gProcInfo[i].pid == pid) {
                gProcInfo[i].user_time = atoi(strchr(line, "u") + 1);
                gProcInfo[i].sys_time = atoi(strchr(line, "s") + 1);
                gProcInfo[i].total_time = atoi(strchr(line, "t") + 1);
            }
        }
    }

    fclose(fp);
}

int main() {
    int i;

    for (i = 0; i < MAX_PROC_NUM; i++) {
        gProcInfo[i].pid = -1;
    }

    while (1) {
        calculateProcUsage();

        for (i = 0; i < MAX_PROC_NUM; i++) {
            if (gProcInfo[i].pid != -1) {
                printf("%s: User time: %ld, System time: %ld, Total time: %ld\n",
                       gProcInfo[i].name,
                       gProcInfo[i].user_time,
                       gProcInfo[i].sys_time,
                       gProcInfo[i].total_time);
            }
        }

        sleep(1);
    }

    return 0;
}