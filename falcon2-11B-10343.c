//Falcon2-11B DATASET v1.0 Category: Modern Encryption ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>

#define MSG_LEN 1000

void handler(int signum) {
    printf("Signal handler called with signal: %d\n", signum);
}

int main() {
    int msg[MSG_LEN];
    srand(time(NULL));
    for(int i = 0; i < MSG_LEN; i++) {
        msg[i] = rand() % 26 + 'A';
    }
    char message[MSG_LEN];
    strcpy(message, "This is a test message");
    for(int i = 0; i < MSG_LEN; i++) {
        message[i] = msg[i];
    }

    pid_t pid = fork();
    if(pid == 0) {
        // Child process
        setvbuf(stdout, NULL, _IONBF, 0);
        int status = 0;
        while(1) {
            sleep(1);
            printf("Child: %s\n", message);
            if(getchar() == '\n') {
                break;
            }
        }
        exit(status);
    } else {
        // Parent process
        struct sigaction sa;
        sa.sa_handler = handler;
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = 0;
        sigaction(SIGINT, &sa, NULL);
        printf("Parent: %s\n", message);
        int i;
        for(i = 0; i < MSG_LEN; i++) {
            printf("%c", message[i]);
        }
        exit(0);
    }
}