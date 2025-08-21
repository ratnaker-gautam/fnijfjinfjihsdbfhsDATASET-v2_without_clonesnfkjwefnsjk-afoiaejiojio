//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: random
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUF_SIZE 1024

int main(int argc, char *argv[])
{
    if (argc!= 2) {
        printf("Usage: %s <ip_address>\n", argv[0]);
        return 1;
    }

    struct sockaddr_in server;
    int sockfd, valread;
    char buffer[MAX_BUF_SIZE];

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr(argv[1]);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect failed");
        return 1;
    }

    while (1) {
        printf("Enter the command: ");
        fgets(buffer, sizeof(buffer), stdin);

        valread = write(sockfd, buffer, strlen(buffer));

        if (valread < 0) {
            perror("write failed");
            return 1;
        }

        printf("You entered: %s\n", buffer);
    }

    return 0;
}