//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: curious
/* This is a curious C Network Ping Test program */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <netdb.h>

#define BUFFER_SIZE 1024
#define TIMEOUT_SECONDS 3

void print_error(const char* message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void print_usage(const char* program_name) {
    printf("Usage: %s <hostname or IP address>\n", program_name);
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    char* hostname = argv[1];
    struct hostent* host_entry = gethostbyname(hostname);

    if (host_entry == NULL) {
        print_error("gethostbyname");
        return EXIT_FAILURE;
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        print_error("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, hostname, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        print_error("connect");
        close(sockfd);
        return EXIT_FAILURE;
    }

    char send_buffer[BUFFER_SIZE];
    memset(send_buffer, 'P', BUFFER_SIZE);
    send(sockfd, send_buffer, BUFFER_SIZE, 0);

    char recv_buffer[BUFFER_SIZE];
    memset(recv_buffer, 'X', BUFFER_SIZE);

    int bytes_received = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);

    if (bytes_received == -1) {
        print_error("recv");
    } else if (bytes_received == 0) {
        printf("Connection timed out.\n");
    } else {
        printf("Received %d bytes:\n", bytes_received);
        printf("%s\n", recv_buffer);
    }

    close(sockfd);
    return EXIT_SUCCESS;
}