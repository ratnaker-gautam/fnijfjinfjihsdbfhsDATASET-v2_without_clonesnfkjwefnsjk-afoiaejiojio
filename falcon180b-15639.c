//Falcon-180B DATASET v1.0 Category: Firewall ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define MAX_COMMANDS 10
#define WHITE_LIST_FILE "whitelist.txt"

char *white_list[MAX_COMMANDS];
int num_white_list_commands = 0;

void read_white_list_file() {
    FILE *file = fopen(WHITE_LIST_FILE, "r");
    if (file == NULL) {
        printf("Error: Could not open white list file.\n");
        exit(1);
    }

    char line[BUFFER_SIZE];
    while (fgets(line, BUFFER_SIZE, file)!= NULL) {
        if (num_white_list_commands >= MAX_COMMANDS) {
            printf("Error: White list is full.\n");
            exit(1);
        }
        white_list[num_white_list_commands] = strdup(line);
        num_white_list_commands++;
    }

    fclose(file);
}

int is_command_white_listed(char *command) {
    for (int i = 0; i < num_white_list_commands; i++) {
        if (strcmp(white_list[i], command) == 0) {
            return 1;
        }
    }
    return 0;
}

void execute_command(char *command) {
    pid_t pid = fork();

    if (pid == -1) {
        printf("Error: Fork failed.\n");
        exit(1);
    } else if (pid == 0) {
        if (is_command_white_listed(command)) {
            system(command);
        } else {
            printf("Error: Command not allowed.\n");
        }
        exit(0);
    } else {
        wait(NULL);
    }
}

int main() {
    read_white_list_file();

    while (1) {
        char buffer[BUFFER_SIZE];
        printf("Enter command: ");
        fgets(buffer, BUFFER_SIZE, stdin);

        char *command = strtok(buffer, "\n");
        execute_command(command);
    }

    return 0;
}