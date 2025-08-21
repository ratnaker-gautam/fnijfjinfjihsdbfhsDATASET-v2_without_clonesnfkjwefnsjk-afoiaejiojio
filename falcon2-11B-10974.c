//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    int sockfd;
    struct sockaddr_in serv_addr;
    int opt = 1;
    int portno = 12345;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket creation error");
        exit(1);
    }

    // Set socket options
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt error");
        exit(1);
    }

    // Create a TCP socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt error");
        exit(1);
    }

    // Assign the address to the socket
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(portno);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connection failed");
        exit(1);
    }

    // Write the IP address and port number to a file
    FILE *fp = fopen("server.txt", "w");
    fprintf(fp, "IP Address: 127.0.0.1\nPort Number: 12345\n");
    fclose(fp);

    // Print the IP address and port number to the console
    printf("IP Address: 127.0.0.1\nPort Number: 12345\n");

    // Close the socket
    close(sockfd);

    return 0;
}