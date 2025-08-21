//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 21
#define BUFFER_SIZE 1024

typedef struct {
    char *server_ip;
    char *username;
    char *password;
} ftp_client_t;

void *ftp_connect(void *arg) {
    ftp_client_t *ftp_client = (ftp_client_t *)arg;
    
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Creating socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Failed to create socket");
        pthread_exit(NULL);
    }

    // Server details
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, ftp_client->server_ip, &server_addr.sin_addr);

    // Connecting to the FTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the server failed");
        close(sockfd);
        pthread_exit(NULL);
    }

    // Greeting from server
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Sending login credentials
    snprintf(buffer, sizeof(buffer), "USER %s\r\n", ftp_client->username);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);
    
    snprintf(buffer, sizeof(buffer), "PASS %s\r\n", ftp_client->password);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Handling commands
    while (1) {
        printf("Enter FTP command (type 'quit' to exit): ");
        fgets(buffer, sizeof(buffer), stdin);
        
        if (strncmp(buffer, "quit", 4) == 0) {
            break;
        }

        send(sockfd, buffer, strlen(buffer), 0);
        recv(sockfd, buffer, sizeof(buffer), 0);
        printf("Server: %s", buffer);
    }

    // Closing the connection
    close(sockfd);
    printf("Disconnected from the FTP server.\n");
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <FTP_SERVER_IP> <USERNAME> <PASSWORD>\n", argv[0]);
        return EXIT_FAILURE;
    }

    ftp_client_t ftp_client;
    ftp_client.server_ip = argv[1];
    ftp_client.username = argv[2];
    ftp_client.password = argv[3];

    pthread_t ftp_thread;
    
    // Creating a new thread for FTP connection
    if (pthread_create(&ftp_thread, NULL, ftp_connect, (void *)&ftp_client) != 0) {
        perror("Failed to create thread");
        return EXIT_FAILURE;
    }

    // Wait for the thread to finish
    pthread_join(ftp_thread, NULL);
    
    return EXIT_SUCCESS;
}