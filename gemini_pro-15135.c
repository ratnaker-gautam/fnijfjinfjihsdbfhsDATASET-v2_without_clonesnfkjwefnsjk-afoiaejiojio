//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <net/if.h>
#include <arpa/inet.h>

#define DRONE_IP "192.168.1.1"
#define DRONE_PORT 8889
#define BUF_SIZE 1024

int main() {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char buf[BUF_SIZE];

    // Create a UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(DRONE_IP);
    servaddr.sin_port = htons(DRONE_PORT);

    // Send a command to the drone
    strcpy(buf, "takeoff");
    n = sendto(sockfd, buf, strlen(buf), 0, (struct sockaddr *)&servaddr, sizeof(servaddr));
    if (n == -1) {
        perror("sendto");
        exit(1);
    }

    // Receive a response from the drone
    n = recvfrom(sockfd, buf, BUF_SIZE, 0, NULL, NULL);
    if (n == -1) {
        perror("recvfrom");
        exit(1);
    }

    // Print the response
    printf("%s\n", buf);

    // Close the socket
    close(sockfd);

    return 0;
}