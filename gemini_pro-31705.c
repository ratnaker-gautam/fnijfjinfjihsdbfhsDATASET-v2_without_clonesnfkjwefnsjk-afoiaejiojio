//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 1024
#define MAX_NUM_ARGS 10

typedef struct {
    char *name;
    char **args;
    int num_args;
} command_t;

command_t *parse_command(char *line) {
    command_t *cmd = malloc(sizeof(command_t));
    char *name = strtok(line, " ");
    cmd->name = strdup(name);
    cmd->args = malloc(sizeof(char *) * MAX_NUM_ARGS);
    int num_args = 0;
    while (name = strtok(NULL, " ")) {
        cmd->args[num_args++] = strdup(name);
    }
    cmd->num_args = num_args;
    return cmd;
}

void free_command(command_t *cmd) {
    free(cmd->name);
    for (int i = 0; i < cmd->num_args; i++) {
        free(cmd->args[i]);
    }
    free(cmd->args);
    free(cmd);
}

int execute_command(command_t *cmd) {
    pid_t pid = fork();
    if (pid == 0) {
        execvp(cmd->name, cmd->args);
        exit(1);
    } else {
        int status;
        waitpid(pid, &status, 0);
        return status;
    }
}

void optimize_boot() {
    // Disable unnecessary services
    command_t *cmd = parse_command("systemctl disable cups");
    execute_command(cmd);
    free_command(cmd);
    cmd = parse_command("systemctl disable bluetooth");
    execute_command(cmd);
    free_command(cmd);

    // Adjust kernel parameters
    char line[MAX_STR_LEN];
    FILE *fp = fopen("/etc/sysctl.conf", "r");
    while (fgets(line, MAX_STR_LEN, fp)) {
        if (strstr(line, "vm.swappiness")) {
            cmd = parse_command("sed -i 's/vm.swappiness=.*/vm.swappiness=10/' /etc/sysctl.conf");
            execute_command(cmd);
            free_command(cmd);
        } else if (strstr(line, "net.ipv4.tcp_timestamps")) {
            cmd = parse_command("sed -i 's/net.ipv4.tcp_timestamps=.*/net.ipv4.tcp_timestamps=0/' /etc/sysctl.conf");
            execute_command(cmd);
            free_command(cmd);
        }
    }
    fclose(fp);

    // Optimize systemd boot process
    cmd = parse_command("systemctl mask plymouth-quit-wait.service");
    execute_command(cmd);
    free_command(cmd);
    cmd = parse_command("systemctl mask plymouth-start.service");
    execute_command(cmd);
    free_command(cmd);

    // Remove unnecessary packages
    cmd = parse_command("apt-get purge cups");
    execute_command(cmd);
    free_command(cmd);
    cmd = parse_command("apt-get purge bluetooth");
    execute_command(cmd);
    free_command(cmd);

    // Reboot the system
    cmd = parse_command("reboot");
    execute_command(cmd);
    free_command(cmd);
}

int main() {
    optimize_boot();
    return 0;
}