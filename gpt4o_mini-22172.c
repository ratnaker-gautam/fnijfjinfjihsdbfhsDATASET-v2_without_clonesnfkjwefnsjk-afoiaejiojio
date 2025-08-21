//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 256
#define LINE_LENGTH 1024

typedef struct {
    char command[MAX_COMMAND_LENGTH];
} BootCommand;

void displayBootCommands(BootCommand *commands, int count) {
    printf("Registered Boot Optimizer Commands:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i + 1, commands[i].command);
    }
}

void addBootCommand(BootCommand *commands, int *count, const char *command) {
    if (*count < MAX_COMMAND_LENGTH) {
        strncpy(commands[*count].command, command, MAX_COMMAND_LENGTH - 1);
        commands[*count].command[MAX_COMMAND_LENGTH - 1] = '\0'; // Ensure null-termination
        (*count)++;
        printf("Command added: %s\n", command);
    } else {
        printf("Cannot add command: maximum limit reached.\n");
    }
}

void executeBootCommands(BootCommand *commands, int count) {
    for (int i = 0; i < count; i++) {
        printf("Executing command: %s\n", commands[i].command);
        int status = system(commands[i].command);
        if (status == -1) {
            perror("Error executing command");
        } else {
            printf("Command executed with status: %d\n", WEXITSTATUS(status));
        }
    }
}

void loadBootCommandsFromFile(BootCommand *commands, int *count, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file for reading");
        return;
    }

    while (fgets(commands[*count].command, MAX_COMMAND_LENGTH, file) && *count < MAX_COMMAND_LENGTH) {
        strtok(commands[*count].command, "\n"); // Remove newline character
        (*count)++;
    }

    fclose(file);
}

void saveBootCommandsToFile(BootCommand *commands, int count, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Failed to open file for writing");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s\n", commands[i].command);
    }

    fclose(file);
}

void showSystemInfo() {
    struct sysinfo sys_info;
    if (sysinfo(&sys_info) == 0) {
        printf("System uptime: %ld days, %ld hours, %ld minutes\n",
               sys_info.uptime / 86400, 
               (sys_info.uptime % 86400) / 3600, 
               (sys_info.uptime % 3600) / 60);
        printf("Total RAM: %lu MB\n", sys_info.totalram / (1024 * 1024));
        printf("Free RAM: %lu MB\n", sys_info.freeram / (1024 * 1024));
    } else {
        perror("Unable to get system info");
    }
}

int main() {
    BootCommand commands[MAX_COMMAND_LENGTH];
    int commandCount = 0;

    // Load existing boot commands from a file
    const char *commandFile = "boot_commands.txt";
    loadBootCommandsFromFile(commands, &commandCount, commandFile);

    // Display the system info
    showSystemInfo();

    // Display the current commands
    displayBootCommands(commands, commandCount);

    // Add new commands
    char newCommand[MAX_COMMAND_LENGTH];
    printf("Enter a new boot command (or type 'exit' to finish adding):\n");
    while (1) {
        printf("> ");
        fgets(newCommand, sizeof(newCommand), stdin);
        strtok(newCommand, "\n"); // Remove newline character

        if (strcmp(newCommand, "exit") == 0) {
            break;
        }
        addBootCommand(commands, &commandCount, newCommand);
    }

    // Save the updated commands to file
    saveBootCommandsToFile(commands, commandCount, commandFile);

    // Execute all boot commands
    executeBootCommands(commands, commandCount);

    return 0;
}