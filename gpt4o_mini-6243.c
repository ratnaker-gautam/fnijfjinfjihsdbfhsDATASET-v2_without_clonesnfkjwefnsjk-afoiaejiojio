//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>

#define MAX_CMD_LEN 1024
#define MAX_HISTORY 10

char *history[MAX_HISTORY];
int history_count = 0;
pthread_mutex_t history_mutex;

void add_to_history(const char *cmd) {
    pthread_mutex_lock(&history_mutex);
    if (history_count < MAX_HISTORY) {
        history[history_count++] = strdup(cmd);
    } else {
        free(history[0]);
        for (int i = 1; i < MAX_HISTORY; i++) {
            history[i - 1] = history[i];
        }
        history[MAX_HISTORY - 1] = strdup(cmd);
    }
    pthread_mutex_unlock(&history_mutex);
}

void print_history() {
    pthread_mutex_lock(&history_mutex);
    for (int i = 0; i < history_count; i++) {
        printf("%d: %s\n", i + 1, history[i]);
    }
    pthread_mutex_unlock(&history_mutex);
}

void free_history() {
    pthread_mutex_lock(&history_mutex);
    for (int i = 0; i < history_count; i++) {
        free(history[i]);
    }
    history_count = 0;
    pthread_mutex_unlock(&history_mutex);
}

void *get_command(void *arg) {
    char cmd[MAX_CMD_LEN];

    while (1) {
        printf("myshell> ");
        if (fgets(cmd, sizeof(cmd), stdin) == NULL) {
            perror("fgets");
            continue;
        }
        cmd[strcspn(cmd, "\n")] = 0; // Remove newline
        if (strcmp(cmd, "exit") == 0) {
            pthread_exit(NULL);
        }
        add_to_history(cmd);
        printf("You entered: %s\n", cmd);
    }
}

int main() {
    pthread_t cmd_thread;
    pthread_mutex_init(&history_mutex, NULL);

    if (pthread_create(&cmd_thread, NULL, get_command, NULL) != 0) {
        perror("Failed to create thread");
        return 1;
    }

    while (1) {
        // Allow thread to run, while main thread can also do other things if needed
        sleep(1);

        // If we had some condition to break, e.g., `exit` from get_command
        if (pthread_join(cmd_thread, NULL) == 0) {
            break;  // Exit if thread is done
        }
    }

    print_history();
    free_history();
    pthread_mutex_destroy(&history_mutex);
    return 0;
}