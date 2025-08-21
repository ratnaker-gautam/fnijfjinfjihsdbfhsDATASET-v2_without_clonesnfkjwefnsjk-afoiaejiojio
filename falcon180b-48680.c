//Falcon-180B DATASET v1.0 Category: Firewall ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define WHITELIST_FILE "/etc/firewall/whitelist.conf"

char *whitelist[MAX_ARGUMENTS];
int num_whitelist_entries = 0;

void load_whitelist() {
    FILE *file = fopen(WHITELIST_FILE, "r");
    if (file == NULL) {
        printf("Error: Unable to open whitelist file.\n");
        exit(1);
    }

    char line[MAX_COMMAND_LENGTH];
    while (fgets(line, MAX_COMMAND_LENGTH, file)!= NULL) {
        whitelist[num_whitelist_entries] = strdup(line);
        num_whitelist_entries++;
    }

    fclose(file);
}

int is_whitelisted(char *command) {
    int i;
    for (i = 0; i < num_whitelist_entries; i++) {
        if (strcmp(command, whitelist[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void execute_command(char *command) {
    pid_t pid;
    int status;

    pid = fork();
    if (pid == 0) {
        execlp(command, command, NULL);
        exit(1);
    } else if (pid < 0) {
        printf("Error: Unable to fork.\n");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
    }
}

int main() {
    load_whitelist();

    while (1) {
        char input[MAX_COMMAND_LENGTH];
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char *command = strtok(input, " ");
        int num_arguments = 0;

        while (command!= NULL) {
            if (num_arguments >= MAX_ARGUMENTS) {
                printf("Error: Too many arguments.\n");
                break;
            }

            if (is_whitelisted(command)) {
                execute_command(command);
            } else {
                printf("Command not allowed.\n");
            }

            command = strtok(NULL, " ");
            num_arguments++;
        }
    }

    return 0;
}