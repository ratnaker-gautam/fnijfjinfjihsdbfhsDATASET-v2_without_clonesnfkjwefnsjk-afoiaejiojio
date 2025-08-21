//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

int main() {
    int server_socket, client_socket, new_socket, len, portno, n;
    char buffer[1024];
    struct sockaddr_in address;
    struct hostent *host;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    portno = htons(8080); // specify the port number

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = portno;

    if (bind(server_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    listen(server_socket, 3); // listen for 3 connections

    while (1) {
        if ((new_socket = accept(server_socket, (struct sockaddr *)NULL, NULL)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        if ((client_socket = accept(server_socket, (struct sockaddr *)NULL, NULL)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        if ((new_socket = accept(server_socket, (struct sockaddr *)NULL, NULL)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Allow only specific IPs to connect
        if (inet_ntop(AF_INET, &(address.sin_addr), buffer, sizeof(buffer))!= NULL) {
            if (strcmp(buffer, "192.168.1.2") == 0) {
                continue;
            }
        }

        // Block specific IPs
        if (strcmp(buffer, "192.168.1.3") == 0) {
            close(new_socket);
            continue;
        }

        printf("Connection from %s established\n", buffer);
        char message[1024];
        int bytes_read;

        while ((bytes_read = read(new_socket, message, sizeof(message))) > 0) {
            printf("Received message: %s\n", message);
            if (strcmp(message, "close") == 0) {
                close(new_socket);
                close(client_socket);
                close(new_socket);
                break;
            }
            else if (strcmp(message, "denied") == 0) {
                close(new_socket);
                close(client_socket);
                close(new_socket);
                break;
            }
            else {
                send(client_socket, message, bytes_read, 0);
                send(new_socket, message, bytes_read, 0);
            }
        }

        printf("Connection from %s closed\n", buffer);
        close(new_socket);
        close(client_socket);
        close(new_socket);
    }

    close(server_socket);
    return 0;
}