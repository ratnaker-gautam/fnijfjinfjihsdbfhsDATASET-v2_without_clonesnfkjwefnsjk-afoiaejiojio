//Falcon-180B DATASET v1.0 Category: System administration ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <ctype.h>
#include <signal.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/time.h>
#include <sys/resource.h>

#define MAX_COMMAND_LENGTH 1024
#define BACKLOG 10
#define PORT "8080"

void handler(int signum) {
    printf("Received signal %d\n", signum);
    exit(0);
}

void child_process(int client_socket) {
    char buffer[1024];
    while(1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if(bytes_received <= 0) {
            break;
        }
        printf("Received message: %s\n", buffer);
        send(client_socket, "Message received", strlen("Message received"), 0);
    }
    close(client_socket);
    exit(0);
}

int main(int argc, char **argv) {
    signal(SIGINT, handler);
    signal(SIGTERM, handler);

    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(atoi(PORT));

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

    listen(server_socket, BACKLOG);

    while(1) {
        int client_socket = accept(server_socket, NULL, NULL);
        printf("New connection on socket %d\n", client_socket);

        pid_t pid = fork();

        if(pid == -1) {
            printf("Fork failed\n");
            exit(1);
        } else if(pid == 0) {
            close(server_socket);
            child_process(client_socket);
        } else {
            close(client_socket);
        }
    }

    return 0;
}