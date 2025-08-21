//GEMINI-pro DATASET v1.0 Category: System administration ; Style: relaxed
// System Administration in Style!

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/resource.h>
#include <sys/sysinfo.h>
#include <sys/wait.h>
#include <signal.h>

// A dash of art and science
void ShowSystemInfo() {
    struct sysinfo info;
    sysinfo(&info);

    printf("CPU Cores: %d\n", info.procs);
    printf("Total RAM: %ld MB\n", info.totalram / 1024 / 1024);
    printf("Free RAM: %ld MB\n", info.freeram / 1024 / 1024);
    printf("Uptime: %.2f days\n", info.uptime / 86400.0);
    printf("Load Average: %.2f\n", info.loads[0] / 65536.0);
}

// Process management with a twist
void ControlProcesses() {
    pid_t pid = fork();

    if (pid == 0) {
        // In child
        printf("Hello from the child, PID: %d\n", getpid());
        sleep(5);
        exit(0);
    } else {
        // In parent
        int status;
        waitpid(pid, &status, 0);
        printf("Child process exited with status: %d\n", WEXITSTATUS(status));
    }
}

// Managing resources with finesse
void SetResourceLimits() {
    struct rlimit lim;

    // Set memory limit
    lim.rlim_cur = lim.rlim_max = 100 * 1024 * 1024;
    setrlimit(RLIMIT_AS, &lim);

    // Show the new limit
    getrlimit(RLIMIT_AS, &lim);
    printf("Current memory limit: %ld MB\n", lim.rlim_cur / 1024 / 1024);
}

int main() {
    // System information at our fingertips
    ShowSystemInfo();

    // Process control with a dash of fun
    ControlProcesses();

    // Resource management with precision
    SetResourceLimits();

    return 0;
}