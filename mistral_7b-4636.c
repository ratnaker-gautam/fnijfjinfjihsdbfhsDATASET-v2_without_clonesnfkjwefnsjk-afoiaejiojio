//MISTRAL-7B DATASET v1.0 Category: System administration ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int opt = 1;
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};
    char *message = "Welcome to the Secure System Admin Tool!";

    if (argc != 2) {
        printf("Usage: %s <password>\n", argv[0]);
        exit(1);
    }

    if (chdir("/root") != 0) {
        perror("Error: Failed to change directory to root.");
        exit(1);
    }

    if (setsid() < 0) {
        perror("Error: Failed to detach from terminal.");
        exit(1);
    }

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error: Failed to create socket.");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error: Failed to bind socket.");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("Error: Failed to listen on socket.");
        exit(1);
    }

    printf("Admin tool started on port %d.\n", PORT);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        read(client_sock, buffer, BUFFER_SIZE);

        if (strcmp(buffer, argv[1]) != 0) {
            send(client_sock, "Access denied.\n", strlen("Access denied.\n"), 0);
            close(client_sock);
            continue;
        }

        send(client_sock, message, strlen(message), 0);

        char command[1024] = {0};
        read(client_sock, command, sizeof(command));

        pid_t pid = fork();

        if (pid < 0) {
            perror("Error: Failed to fork process.");
            close(client_sock);
            continue;
        }

        if (pid == 0) {
            setgid(getgid());
            setuid(getuid());

            int ret = system(command);
            if (ret == -1) {
                perror("Error: Failed to execute command.");
                exit(1);
            }

            exit(0);
        } else {
            wait(NULL);
            close(client_sock);
        }
    }

    return 0;
}