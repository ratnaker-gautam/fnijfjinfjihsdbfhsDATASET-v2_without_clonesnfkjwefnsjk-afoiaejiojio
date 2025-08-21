//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/tcp.h>

// Function to check the network quality
int checkNetworkQuality() {
    // Create a TCP socket
    int sockfd;
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(80);
    serv_addr.sin_addr.s_addr = inet_addr("8.8.8.8");
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        return -1;
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        printf("Connection failed\n");
        return -1;
    }

    // Send a GET request
    char request[1024];
    memset(request, 0, sizeof(request));
    snprintf(request, sizeof(request), "GET / HTTP/1.1\r\nHost: google.com\r\n\r\n");
    write(sockfd, request, strlen(request));

    // Receive the response
    char response[1024];
    memset(response, 0, sizeof(response));
    int numRead = read(sockfd, response, sizeof(response));
    if (numRead == -1) {
        printf("Error reading from socket\n");
        return -1;
    }

    // Close the socket
    close(sockfd);

    // Check the response code
    if (response[0]!= '3' || response[1]!= '0' || response[2]!= '0') {
        printf("Error: Response code %d\n", response[0] - '0');
        return -1;
    }

    // Check the response time
    struct timeval start, end;
    gettimeofday(&start, NULL);
    read(sockfd, response, sizeof(response));
    gettimeofday(&end, NULL);
    double responseTime = (end.tv_sec - start.tv_sec) * 1000 + (end.tv_usec - start.tv_usec) / 1000;
    if (responseTime > 500) {
        printf("Error: Response time %.2f ms\n", responseTime);
        return -1;
    }

    printf("Network quality: Good\n");
    return 0;
}

int main() {
    int result = checkNetworkQuality();
    if (result == 0) {
        printf("Network quality: Good\n");
    } else {
        printf("Network quality: Bad\n");
    }
    return 0;
}