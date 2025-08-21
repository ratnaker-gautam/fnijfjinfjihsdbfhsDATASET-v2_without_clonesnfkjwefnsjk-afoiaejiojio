//Falcon2-11B DATASET v1.0 Category: Port Scanner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 80
#define MAX_BUFFER 1024

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <target_ip>\n", argv[0]);
        return 1;
    }

    struct sockaddr_in server_addr;
    int sockfd, bytes_read;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
    server_addr.sin_port = htons(PORT);

    bytes_read = connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr));
    if (bytes_read < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    printf("Connection established to %s:%d\n", argv[1], PORT);

    char buffer[MAX_BUFFER];
    int num_read;

    num_read = read(sockfd, buffer, sizeof(buffer));
    if (num_read <= 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    printf("Received %d bytes:\n%s\n", num_read, buffer);

    close(sockfd);

    return 0;
}