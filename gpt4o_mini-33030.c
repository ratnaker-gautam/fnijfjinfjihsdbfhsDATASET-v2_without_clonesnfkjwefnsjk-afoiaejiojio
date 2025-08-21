//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

void handle_client(int client_sock);

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;

    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(server_sock, MAX_CLIENTS);
    printf("\033[1;32mServer is running on port %d!\033[0m\n", PORT);

    client_len = sizeof(client_addr);
    while (1) {
        client_sock = accept(server_sock, (struct sockaddr *) &client_addr, &client_len);
        if (client_sock < 0) {
            perror("ERROR on accept");
            continue;
        }
        
        printf("\033[1;34mNew client connected: %s\033[0m\n", inet_ntoa(client_addr.sin_addr));
        
        if (fork() == 0) {
            close(server_sock);
            handle_client(client_sock);
            exit(0);
        }
        close(client_sock);
    }
    
    close(server_sock);
    return 0;
}

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    int n;

    while (1) {
        bzero(buffer, BUFFER_SIZE);
        n = read(client_sock, buffer, BUFFER_SIZE - 1);
        if (n <= 0) {
            printf("\033[1;31mClient disconnected.\033[0m\n");
            break;
        }
        
        printf("\033[1;36mReceived message: %s\033[0m", buffer);
        
        // Echo the message to the client!
        n = write(client_sock, buffer, strlen(buffer));
        if (n < 0) {
            perror("ERROR writing to socket");
        }
    }
    
    close(client_sock);
}