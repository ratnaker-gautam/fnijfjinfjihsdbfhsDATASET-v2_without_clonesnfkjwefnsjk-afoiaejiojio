//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_LINE 1024

struct client_info {
    int sockfd;
    struct sockaddr_in addr;
    pthread_t tid;
};

void *handle_client(void *arg) {
    struct client_info *client = (struct client_info *)arg;
    int sockfd = client->sockfd;
    struct sockaddr_in addr = client->addr;
    
    char buf[MAX_LINE];
    while (1) {
        int len = read(sockfd, buf, MAX_LINE);
        if (len <= 0) {
            printf("Client disconnected\n");
            break;
        }
        
        buf[len] = '\0';
        printf("Received: %s\n", buf);
        
        if (strcmp(buf, "QUIT\r\n") == 0) {
            printf("Client requested to quit\n");
            break;
        }
        
        char *response = "Received: ";
        strcat(response, buf);
        strcat(response, "\r\n");
        write(sockfd, response, strlen(response));
    }
    
    close(sockfd);
    free(client);
    return NULL;
}

int main() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }
    
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Failed to bind socket");
        exit(EXIT_FAILURE);
    }
    
    if (listen(sockfd, 5) < 0) {
        perror("Failed to listen on socket");
        exit(EXIT_FAILURE);
    }
    
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sockfd < 0) {
            perror("Failed to accept client connection");
            continue;
        }
        
        struct client_info *client = malloc(sizeof(struct client_info));
        if (!client) {
            perror("Failed to allocate memory for client info");
            close(client_sockfd);
            continue;
        }
        
        client->sockfd = client_sockfd;
        client->addr = client_addr;
        
        pthread_create(&client->tid, NULL, handle_client, client);
    }
    
    close(sockfd);
    return 0;
}