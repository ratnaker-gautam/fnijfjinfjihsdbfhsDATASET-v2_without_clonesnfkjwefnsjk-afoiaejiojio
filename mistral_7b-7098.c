//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT_MIN 1
#define PORT_MAX 65535

void print_banner() {
    printf("\n----------------------------------------------------------------------\n");
    printf("|                       SHERLOCK PORT SCANNER                         |\n");
    printf("|                              v1.0                                   |\n");
    printf("|                 Created by Dr. Watson                              |\n");
    printf("|                          %s                                        |\n", __TIME__);
    printf("----------------------------------------------------------------------|\n");
}

int is_open_port(int port) {
    int sockfd, ret;
    struct sockaddr_in server_address;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation error");
        return 1;
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr);

    ret = connect(sockfd, (struct sockaddr *)&server_address, sizeof(server_address));

    if (ret < 0) {
        perror("connection failed");
        close(sockfd);
        return 1;
    }

    close(sockfd);
    return 0;
}

void scan_ports(int start_port, int end_port) {
    int port, i;

    printf("Scanning ports from %d to %d...\n", start_port, end_port);

    for (port = start_port; port <= end_port; port++) {
        i = port;
        if (is_open_port(port)) {
            printf("Port %2d is open.\n", i);
        }
    }
}

int main(int argc, char *argv[]) {
    int port_start, port_end;

    print_banner();

    if (argc != 3) {
        printf("Usage : %s <start_port> <end_port>\n", argv[0]);
        return 1;
    }

    port_start = atoi(argv[1]);
    port_end = atoi(argv[2]);

    if (port_start < PORT_MIN || port_end > PORT_MAX) {
        printf("Invalid port range. Please provide a valid port range.\n");
        return 1;
    }

    scan_ports(port_start, port_end);

    return 0;
}