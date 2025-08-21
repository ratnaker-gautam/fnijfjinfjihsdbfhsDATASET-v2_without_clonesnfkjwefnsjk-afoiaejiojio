//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: random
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
    printf("\n------------------------------------------------------\n");
    printf("|                   PORT SCANNER                       |\n");
    printf("|------------------------------------------------------|\n");
    printf("| This is a simple port scanner to check open ports     |\n");
    printf("| on a given target IP address                         |\n");
    printf("|------------------------------------------------------|\n");
    printf("| Developed by: The Mysterious Coder                     |\n");
    printf("| Date: %s                                             |\n", ctime(time(NULL)));
    printf("------------------------------------------------------|\n");
}

void check_port(int port) {
    int sockfd;
    struct sockaddr_in serv_addr;
    char host[128];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error opening socket");
        exit(EXIT_FAILURE);
    }

    memset((char *) &serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);

    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error connecting to socket");
        close(sockfd);
        return;
    }

    printf("\nPort %d is open\n", port);
    close(sockfd);
}

int main(int argc, char *argv[]) {
    int i, q;

    if (argc != 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    print_banner();

    for (i = PORT_MIN; i <= PORT_MAX; i++) {
        check_port(i);
        sleep(0.01); // Wait for a short time before checking the next port
    }

    printf("\nScanning completed. All open ports have been identified.\n");
    return 0;
}