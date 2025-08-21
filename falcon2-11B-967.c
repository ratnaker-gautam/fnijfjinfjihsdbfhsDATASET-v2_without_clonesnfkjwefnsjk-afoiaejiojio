//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <unistd.h>
#include <string.h>
#include <strings.h>
#include <errno.h>
#include <netdb.h>
#include <sys/wait.h>
#include <signal.h>

#define BUF_SIZE 1024
#define PORT 8080

void handle_client(int sock, int client_sock, char *request, char *response);

int main() {
    int server_sock, new_sock, new_client_sock, new_client_pid, i;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    char buf[BUF_SIZE];
    char* request;
    char* response;

    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_sock, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    for (;;) {
        client_len = sizeof(client_addr);
        new_client_sock = accept(server_sock, (struct sockaddr *) &client_addr, &client_len);
        if (new_client_sock < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("New client connection: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        request = malloc(BUF_SIZE);
        response = malloc(BUF_SIZE);
        i = 0;

        while (1) {
            bzero(buf, BUF_SIZE);
            new_client_pid = fork();
            if (new_client_pid == 0) {
                printf("Child process started\n");
                dup2(new_client_sock, 0);
                close(new_client_sock);
                execvp("./client", NULL);
            }
            else {
                printf("Parent process started\n");
                close(new_client_sock);
                while (1) {
                    read(new_client_sock, buf, BUF_SIZE);
                    printf("%s", buf);
                    if (strcmp(buf, "GET / HTTP/1.1\r\nHost: localhost:8080\r\n\r\n") == 0) {
                        break;
                    }
                }
                break;
            }
        }

        close(new_client_sock);
        close(server_sock);
    }

    return 0;
}

void handle_client(int sock, int client_sock, char *request, char *response) {
    char buf[BUF_SIZE];
    char *http_response = "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n\r\n"
            "<html><head><title>C Proxy</title></head>"
            "<body><h1>This is a simple C HTTP Proxy</h1></body></html>";

    read(client_sock, request, BUF_SIZE);
    printf("%s", request);
    write(sock, http_response, strlen(http_response));
    close(client_sock);
    close(sock);
}