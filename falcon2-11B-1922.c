//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];
    char username[] = "john";
    char password[] = "password";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(21);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    printf("Username: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = 0;
    if (strcmp(buffer, username)!= 0) {
        printf("Invalid username\n");
        exit(1);
    }

    printf("Password: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = 0;
    if (strcmp(buffer, password)!= 0) {
        printf("Invalid password\n");
        exit(1);
    }

    printf("FTP client connected successfully!\n");
    printf("Enter command: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = 0;

    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0) {
        perror("ERROR sending data");
        exit(1);
    }

    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("ERROR receiving data");
        exit(1);
    }

    printf("%s\n", buffer);

    close(sockfd);
    return 0;
}