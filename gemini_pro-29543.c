//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 143

// Cyberpunk-themed functions
void neonSign(char *msg) {
    printf("\n");
    for (int i = 0; i < strlen(msg); i++) {
        printf("%c", msg[i]);
        usleep(50000);
    }
    printf("\n");
}

void matrixRain() {
    char rain[100][100];
    int i, j;
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            rain[i][j] = ' ';
        }
    }
    while (1) {
        for (i = 0; i < 100; i++) {
            for (j = 0; j < 100; j++) {
                if (rand() % 100 > 95) {
                    rain[i][j] = rand() % 2 ? '0' : '1';
                }
            }
        }
        for (i = 0; i < 100; i++) {
            for (j = 0; j < 100; j++) {
                printf("%c", rain[i][j]);
            }
            printf("\n");
        }
        usleep(100000);
    }
}

int main() {
    // Matrix rain effect
    matrixRain();

    // Neon sign welcome message
    neonSign("Welcome to the Neon City IMAP Client");

    // Socket initialization
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return -1;
    }

    // Server address and port
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        perror("Invalid server IP address");
        return -1;
    }

    // Connect to the IMAP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        return -1;
    }

    // Receive the server response
    char buffer[1024];
    int nrecv = recv(sockfd, buffer, sizeof(buffer), 0);
    if (nrecv < 0) {
        perror("Receive failed");
        return -1;
    }

    // Cyberpunk-themed response printing
    neonSign(buffer);

    // Send a message to the server
    char msg[] = "Hello from the Neon City";
    int nsent = send(sockfd, msg, strlen(msg), 0);
    if (nsent < 0) {
        perror("Send failed");
        return -1;
    }

    // Receive the server response
    nrecv = recv(sockfd, buffer, sizeof(buffer), 0);
    if (nrecv < 0) {
        perror("Receive failed");
        return -1;
    }

    // Cyberpunk-themed response printing
    neonSign(buffer);

    // Close the connection
    close(sockfd);

    return 0;
}