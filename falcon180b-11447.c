//Falcon-180B DATASET v1.0 Category: Firewall ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define PORT 8080
#define ALLOWED_IP "192.168.1.100"

void handle_connection(int client_socket);

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_socket, 5);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &(((struct sockaddr_in *)client_socket)->sin_addr), client_ip, INET_ADDRSTRLEN);

        if (strcmp(client_ip, ALLOWED_IP) == 0) {
            handle_connection(client_socket);
        } else {
            close(client_socket);
        }
    }

    return 0;
}

void handle_connection(int client_socket) {
    char buffer[BUF_SIZE];
    while (1) {
        memset(buffer, 0, BUF_SIZE);
        recv(client_socket, buffer, BUF_SIZE, 0);
        char *request = strtok(buffer, " ");
        if (request == NULL) {
            break;
        }
        if (strcmp(request, "GET") == 0) {
            char *url = strtok(NULL, " ");
            if (url == NULL) {
                continue;
            }
            char *response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n";
            strcat(response, "<html><body><h1>Welcome to our website!</h1></body></html>");
            send(client_socket, response, strlen(response), 0);
        } else {
            char *response = "HTTP/1.1 400 Bad Request\r\nConnection: close\r\n\r\n";
            send(client_socket, response, strlen(response), 0);
        }
    }
    close(client_socket);
}