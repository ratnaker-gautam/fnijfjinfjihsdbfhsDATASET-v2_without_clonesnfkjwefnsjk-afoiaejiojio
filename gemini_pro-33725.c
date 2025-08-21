//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 100

typedef struct {
	char *args[MAX_ARGS];
	int num_args;
} command_t;

void print_prompt() {
	printf("msh> ");
}

int parse_command(char *line, command_t *cmd) {
	char *token;
	int i = 0;

	token = strtok(line, " ");
	while (token != NULL) {
		cmd->args[i++] = token;
		token = strtok(NULL, " ");
	}
	cmd->num_args = i;

	return 0;
}

int execute_command(command_t *cmd) {
	pid_t pid;

	pid = fork();
	if (pid == 0) {
		execvp(cmd->args[0], cmd->args);
		perror("execvp");
		exit(1);
	} else if (pid > 0) {
		waitpid(pid, NULL, 0);
	} else {
		perror("fork");
		return 1;
	}

	return 0;
}

int main() {
	char line[MAX_LINE_LENGTH];
	command_t cmd;

	while (1) {
		print_prompt();
		fgets(line, MAX_LINE_LENGTH, stdin);

		if (strcmp(line, "exit\n") == 0) {
			break;
		}

		parse_command(line, &cmd);
		execute_command(&cmd);
	}

	return 0;
}