//Falcon-180B DATASET v1.0 Category: Firewall ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define MAX_LINE 1024
#define MAX_CONNECTIONS 10
#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }
    if (listen(server_socket, MAX_CONNECTIONS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }
    printf("Server started on port %d\n", SERVER_PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }
        printf("Connection accepted\n");
        char buffer[MAX_LINE];
        while (1) {
            memset(buffer, 0, MAX_LINE);
            int bytes_received = recv(client_socket, buffer, MAX_LINE, 0);
            if (bytes_received <= 0) {
                printf("Connection closed\n");
                close(client_socket);
                break;
            }
            printf("Received: %s\n", buffer);
            char* request_method = strtok(buffer, " ");
            char* request_path = strtok(NULL, " ");
            if (request_method == NULL || request_path == NULL) {
                printf("Invalid request\n");
                continue;
            }
            if (strcmp(request_method, "GET") == 0) {
                FILE* file = fopen(request_path, "r");
                if (file == NULL) {
                    printf("File not found\n");
                    continue;
                }
                char* response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: ";
                int file_size = 0;
                char ch;
                while ((ch = fgetc(file))!= EOF) {
                    file_size++;
                }
                rewind(file);
                response[strlen(response)] = '\0';
                sprintf(response + strlen(response), "%d\r\n\r\n", file_size);
                send(client_socket, response, strlen(response), 0);
                char buffer[MAX_LINE];
                while (fgets(buffer, MAX_LINE, file)!= NULL) {
                    send(client_socket, buffer, strlen(buffer), 0);
                }
                fclose(file);
            } else {
                printf("Method not supported\n");
            }
        }
    }
    return 0;
}