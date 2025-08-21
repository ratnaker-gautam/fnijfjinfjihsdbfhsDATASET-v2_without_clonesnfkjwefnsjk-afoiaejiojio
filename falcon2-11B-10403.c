//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <signal.h>
#include <time.h>

#define PORT 8080
#define BACKLOG 5
#define BUFSIZ 1024

// Packet structure
struct Packet {
    int seq;
    int ack;
    int cksum;
    char data[BUFSIZ];
};

int main(int argc, char *argv[]) {
    // Create a socket
    int sockfd;
    struct sockaddr_in serverAddr;
    int opt = 1;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Initialize serverAddr
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to the serverAddr
    if (bind(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Set socket option to reuse the address
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, BACKLOG) < 0) {
        perror("listen");
        exit(1);
    }

    struct Packet pkt;
    int numBytes = 0;

    while (1) {
        // Accept incoming connection
        int clientSocket = accept(sockfd, NULL, NULL);
        if (clientSocket < 0) {
            perror("accept");
            exit(1);
        }

        // Receive the packet
        numBytes = recv(clientSocket, pkt.data, BUFSIZ, 0);
        if (numBytes <= 0) {
            perror("recv");
            exit(1);
        }

        // Process the packet
        int seq = pkt.seq;
        int ack = pkt.ack;
        int cksum = pkt.cksum;
        char data[BUFSIZ];
        strcpy(data, pkt.data);

        // Check if the packet is a request
        if (strcmp(data, "GET / HTTP/1.1\r\n") == 0) {
            // Generate response
            char response[BUFSIZ];
            strcpy(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n");
            strcat(response, "<html><head><title>Intrusion Detection System</title></head><body><h1>Welcome to the Intrusion Detection System</h1><p>This system detects any suspicious activity on the network.</p></body></html>");

            // Calculate the checksum
            int checksum = 0;
            int i;
            for (i = 0; i < strlen(response); i++) {
                checksum += response[i];
            }
            checksum %= 256;

            // Modify the packet
            pkt.seq = htonl(seq + 1);
            pkt.ack = htonl(ack + 1);
            pkt.cksum = htons(checksum);
            strcpy(pkt.data, response);

            // Send the modified packet
            numBytes = send(clientSocket, &pkt, sizeof(pkt), 0);
            if (numBytes < 0) {
                perror("send");
                exit(1);
            }

            // Close the connection
            close(clientSocket);
            break;
        }
    }

    close(sockfd);
    return 0;
}