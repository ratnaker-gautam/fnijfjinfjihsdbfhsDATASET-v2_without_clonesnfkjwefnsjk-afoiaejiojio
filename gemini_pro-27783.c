//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_PROC_NAME_LEN 16
#define MAX_PROC_NUM 1024

struct proc_info {
    pid_t pid;
    char name[MAX_PROC_NAME_LEN + 1];
    uid_t uid;
    gid_t gid;
    long rss;
    long vsize;
    long cpu_time;
    char state;
};

int compare_proc_info(const void *a, const void *b) {
    const struct proc_info *pa = a;
    const struct proc_info *pb = b;

    return pa->pid - pb->pid;
}

int main(int argc, char *argv[]) {
    struct proc_info proc_info[MAX_PROC_NUM];
    int num_proc_info;
    int i;
    char proc_path[256];
    char line[256];
    FILE *fp;
    long total_rss = 0;
    long total_vsize = 0;
    long total_cpu_time = 0;

    // Get the list of processes
    num_proc_info = 0;
    fp = fopen("/proc", "r");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (line[0] >= '0' && line[0] <= '9') {
            proc_info[num_proc_info].pid = atoi(line);
            snprintf(proc_path, sizeof(proc_path), "/proc/%d/stat", proc_info[num_proc_info].pid);
            fp = fopen(proc_path, "r");
            if (fp == NULL) {
                perror("fopen");
                return 1;
            }
            fgets(line, sizeof(line), fp);
            fclose(fp);
            sscanf(line, "%*d %s %c %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*Ld %*Ld %*Ld %*Ld %*Ld %*Ld %*Ld %*Ld %*Ld %*Ld %*Ld %*Ld %*Ld %*Ld %*Ld %*Ld %*Ld %*Ld %*Ld %*Ld",
                   proc_info[num_proc_info].name, &proc_info[num_proc_info].state);
            snprintf(proc_path, sizeof(proc_path), "/proc/%d/statm", proc_info[num_proc_info].pid);
            fp = fopen(proc_path, "r");
            if (fp == NULL) {
                perror("fopen");
                return 1;
            }
            fgets(line, sizeof(line), fp);
            fclose(fp);
            sscanf(line, "%*d %Ld", &proc_info[num_proc_info].rss);
            snprintf(proc_path, sizeof(proc_path), "/proc/%d/status", proc_info[num_proc_info].pid);
            fp = fopen(proc_path, "r");
            if (fp == NULL) {
                perror("fopen");
                return 1;
            }
            while (fgets(line, sizeof(line), fp) != NULL) {
                if (strncmp(line, "Uid:", 4) == 0) {
                    sscanf(line, "Uid:\t%d", &proc_info[num_proc_info].uid);
                } else if (strncmp(line, "Gid:", 4) == 0) {
                    sscanf(line, "Gid:\t%d", &proc_info[num_proc_info].gid);
                } else if (strncmp(line, "VmSize:", 7) == 0) {
                    sscanf(line, "VmSize:\t%Ld kB", &proc_info[num_proc_info].vsize);
                } else if (strncmp(line, "CpuTime:", 8) == 0) {
                    sscanf(line, "CpuTime:\t%Ld", &proc_info[num_proc_info].cpu_time);
                }
            }
            fclose(fp);
            num_proc_info++;
        }
    }
    fclose(fp);

    // Sort the processes by PID
    qsort(proc_info, num_proc_info, sizeof(struct proc_info), compare_proc_info);

    // Print the process information
    printf("PID\tName\t\tUID\tGID\tRSS\tVSZ\tCPU%\tState\n");
    printf("--------------------------------------------------------------------------\n");
    for (i = 0; i < num_proc_info; i++) {
        printf("%d\t%-16s\t%d\t%d\t%ld kB\t%ld kB\t%ld%%\t%c\n",
               proc_info[i].pid, proc_info[i].name, proc_info[i].uid, proc_info[i].gid,
               proc_info[i].rss, proc_info[i].vsize, proc_info[i].cpu_time / sysconf(_SC_CLK_TCK),
               proc_info[i].state);
        total_rss += proc_info[i].rss;
        total_vsize += proc_info[i].vsize;
        total_cpu_time += proc_info[i].cpu_time;
    }

    // Print the total resource usage
    printf("--------------------------------------------------------------------------\n");
    printf("Total:\t%-16s\t\t%ld kB\t%ld kB\t%ld%%\n", "", total_rss, total_vsize,
           total_cpu_time / sysconf(_SC_CLK_TCK));

    return 0;
}