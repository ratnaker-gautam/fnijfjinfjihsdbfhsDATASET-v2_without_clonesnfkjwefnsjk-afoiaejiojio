//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 1024

char **cmd_history(int **history, int *size, char **cmd) {
    int i, new_size;
    char **new_history = NULL;

    if (*size == 0) {
        *history = malloc(sizeof(char *) * MAX_CMD_LEN);
        *size = MAX_CMD_LEN;
    } else if (*size < MAX_CMD_LEN) {
        new_size = (*size) * 2;
        new_history = malloc(sizeof(char *) * new_size);
        for (i = 0; i < *size; i++) {
            new_history[i] = history[i];
        }
        free(history);
        *history = new_history;
        *size = new_size;
    }

    cmd_add(*history, cmd);

    return history;
}

void cmd_add(char **history, char **cmd) {
    int i;

    for (i = 0; history[i] != NULL && strcmp(history[i], cmd) != 0; i++) {}

    history[i] = strdup(*cmd);
}

int main() {
    int history_size = 0;
    char **history = NULL;
    char cmd[MAX_CMD_LEN];

    while (1) {
        printf("$ ");
        fgets(cmd, MAX_CMD_LEN, stdin);

        if (strcmp(cmd, "exit") == 0) {
            exit(0);
        }

        history = cmd_history(&history, &history_size, cmd);

        printf("History: \n");
        for (int i = 0; history[i] != NULL; i++) {
            printf("%d. %s\n", i + 1, history[i]);
        }
    }

    return 0;
}