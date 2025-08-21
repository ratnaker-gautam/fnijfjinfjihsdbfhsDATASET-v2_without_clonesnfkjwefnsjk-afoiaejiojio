//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: peaceful
#include <stdio.h>
#include <sys/sysctl.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PROC_NUM 1024

int main()
{
    int i, pid, status, process_num = 0;
    char buf[256];
    FILE *fp;

    system("clear");

    fp = fopen("/proc/pid/status", "r");

    printf("           Process Viewer\n");
    printf("-------------------------\n");
    printf("PID\t\tName\t\tState\t\tCPU Usage\n");
    printf("-------------------------\n");

    while (process_num < MAX_PROC_NUM)
    {
        pid = getpid();
        snprintf(buf, sizeof(buf), "/proc/pid/%d/status", pid);
        FILE *fp2 = fopen(buf, "r");
        fscanf(fp2, "%*s %*s %*s %*s %*s %*s %*s", buf);
        fclose(fp2);

        status = atoi(buf);
        printf("%4d\t\t%s\t\t%s\t\t%s%%\n", pid, buf, pid_to_state(status), get_cpu_usage(pid));
        process_num++;
    }

    fclose(fp);

    return 0;
}

int pid_to_state(int status)
{
    switch (status & 0x1F)
    {
        case 0:
            return "SL";
        case 1:
            return "RN";
        case 2:
            return "BG";
        case 3:
            return "WP";
        case 4:
            return "CD";
        case 5:
            return "TR";
        case 6:
            return "ST";
        case 7:
            return "HI";
        default:
            return "Unknown";
    }
}

int get_cpu_usage(int pid)
{
    int vcpu_time, total_time;
    char buf[256];

    snprintf(buf, sizeof(buf), "/proc/pid/%d/stat", pid);
    FILE *fp = fopen(buf, "r");
    fscanf(fp, "%*s %*s %*s %*s %*s %*s %*s %*s", buf);
    fclose(fp);

    vcpu_time = atoi(buf);
    total_time = vcpu_time + get_idle_time(pid);

    return (int) ((double) vcpu_time * 100.0 / (double) total_time);
}

int get_idle_time(int pid)
{
    char buf[256];

    snprintf(buf, sizeof(buf), "/proc/pid/%d/stat", pid);
    FILE *fp = fopen(buf, "r");
    fscanf(fp, "%*s %*s %*s %*s %*s %*s %*s", buf);
    fclose(fp);

    return atoi(buf);
}