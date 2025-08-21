//GEMINI-pro DATASET v1.0 Category: System administration ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// Color definitions for text formatting
#define ANSI_COLOR_RED    "\x1b[31m"
#define ANSI_COLOR_GREEN  "\x1b[32m"
#define ANSI_COLOR_YELLOW "\x1b[33m"
#define ANSI_COLOR_BLUE   "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN   "\x1b[36m"
#define ANSI_COLOR_RESET  "\x1b[0m"

// Function to print system information on the terminal
void printSystemInfo() {
    // Command strings to get system information
    // %s - string, %d - integer, %f - floating point
    char uname_cmd[] = "uname -srm";
    char hostname_cmd[] = "hostname";
    char uptime_cmd[] = "uptime";
    char loadavg_cmd[] = "cat /proc/loadavg";
    char mem_cmd[] = "free -m";
    char disk_cmd[] = "df -h";

    // Execute the commands using popen() and read the output
    FILE *fp;
    char buf[256];

    fp = popen(uname_cmd, "r");
    fgets(buf, sizeof(buf), fp);
    printf(ANSI_COLOR_GREEN "%s" ANSI_COLOR_RESET, buf);
    pclose(fp);

    fp = popen(hostname_cmd, "r");
    fgets(buf, sizeof(buf), fp);
    printf(ANSI_COLOR_BLUE "Hostname: %s" ANSI_COLOR_RESET, buf);
    pclose(fp);

    fp = popen(uptime_cmd, "r");
    fgets(buf, sizeof(buf), fp);
    printf(ANSI_COLOR_YELLOW "%s" ANSI_COLOR_RESET, buf);
    pclose(fp);

    fp = popen(loadavg_cmd, "r");
    fgets(buf, sizeof(buf), fp);
    printf(ANSI_COLOR_MAGENTA "Load average: %s" ANSI_COLOR_RESET, buf);
    pclose(fp);

    fp = popen(mem_cmd, "r");
    while (fgets(buf, sizeof(buf), fp)) {
        if (strstr(buf, "Mem")) {
            printf(ANSI_COLOR_CYAN "%s" ANSI_COLOR_RESET, buf);
        }
    }
    pclose(fp);

    fp = popen(disk_cmd, "r");
    while (fgets(buf, sizeof(buf), fp)) {
        if (!strstr(buf, "Filesystem")) {
            printf("%s", buf);
        }
    }
    pclose(fp);
}

// Function to create a new process and execute a command
void createProcess(const char *cmd) {
    pid_t pid;

    pid = fork();
    if (pid == 0) {
        // Child process
        execlp("/bin/sh", "sh", "-c", cmd, NULL);
        exit(EXIT_FAILURE);
    } else if (pid > 0) {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            printf("Command \"%s\" executed successfully.\n", cmd);
        } else {
            printf("Error executing command \"%s\".\n", cmd);
        }
    } else {
        // Error creating process
        perror("fork");
        exit(EXIT_FAILURE);
    }
}

// Main function
int main() {
    int choice;

    while (1) {
        printf("\n\n");
        printf("** System Administration Menu **\n");
        printf("-----------------------------\n");
        printf("1. Print System Information\n");
        printf("2. Create a New Process\n");
        printf("3. Exit\n");
        printf("-----------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printSystemInfo();
            break;
        case 2:
            char cmd[256];
            printf("Enter the command to execute: ");
            scanf(" %[^\n]%*c", cmd);
            createProcess(cmd);
            break;
        case 3:
            printf("Exiting the program.\n");
            exit(EXIT_SUCCESS);
        default:
            printf("Invalid choice. Please choose a number between 1 and 3.\n");
        }
    }

    return 0;
}