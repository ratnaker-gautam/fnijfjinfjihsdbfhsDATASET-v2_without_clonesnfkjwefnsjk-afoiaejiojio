//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/resource.h>
#include <sys/utsname.h>

int main() {
    // Behold, the all-seeing Process Peeker!
    struct utsname sysinfo;

    // Gear up, let's dive into the system's guts!
    if (uname(&sysinfo) == 0) {
        printf("**Drumroll, please!** The majestic system's name is: %s\n", sysinfo.sysname);
    } else {
        printf("Blast it! Something's amiss, I can't uncover the system's name.\n");
    }

    // Ready to unveil the processes marching through this realm!
    printf("**Get ready for the grand procession!** Processes, line up!\n");
    pid_t mypid = getpid();  // My humble abode's address
    long unsigned int proc_count = 0;

    for (pid_t pid = 1; pid <= mypid; pid++) {
        // Knock, knock! Is anyone home at this address?
        if (kill(pid, 0) == 0) {
            proc_count++;

            // Unveil the secrets of these processes!
            char path[256];
            snprintf(path, sizeof(path), "/proc/%d/status", pid);

            FILE *fp = fopen(path, "r");
            if (fp != NULL) {
                char line[512];
                while (fgets(line, sizeof(line), fp) != NULL) {
                    // **Name:** The process's alias
                    if (strstr(line, "Name:")) {
                        printf("\t**Name:** %s", line + 6);
                    }
                    // **State:** Running, sleeping, zombied?
                    else if (strstr(line, "State:")) {
                        printf("\t**State:** %s", line + 7);
                    }
                    // **PID:** The process's unique identity
                    else if (strstr(line, "Pid:")) {
                        printf("\t**PID:** %s", line + 5);
                    }
                    // **PPID:** Its proud parent's PID
                    else if (strstr(line, "PPid:")) {
                        printf("\t**PPID:** %s", line + 6);
                    }
                }

                fclose(fp);
                printf("\n");
            }
        }
    }

    // And the grand total is...
    printf("And behold, the realm echoes with the presence of %lu processes!\n", proc_count);

    return 0;
}