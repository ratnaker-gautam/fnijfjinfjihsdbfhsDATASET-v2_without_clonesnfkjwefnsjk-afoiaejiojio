//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>

#define PORT 31415
#define KEY "aBcDeFgHiJkLmNopQrStUvWxYz"

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256], encrypted_buffer[256], decrypted_buffer[256];
    int i, j;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));
    listen(sockfd, 5);

    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);

    while (1) {
        recv(newsockfd, buffer, 256, 0);
        printf("Received string: %s\n", buffer);

        // Custom encryption algorithm
        for (i = 0; i < strlen(buffer); i++) {
            for (j = 0; j < strlen(KEY); j++) {
                if (buffer[i] == KEY[j]) {
                    encrypted_buffer[i] = KEY[(j + 1) % strlen(KEY)];
                    break;
                }
                encrypted_buffer[i] = buffer[i];
            }
        }

        send(newsockfd, encrypted_buffer, strlen(encrypted_buffer), 0);

        // Custom decryption algorithm
        for (i = 0; i < strlen(encrypted_buffer); i++) {
            for (j = 0; j < strlen(KEY); j++) {
                if (encrypted_buffer[i] == KEY[j]) {
                    decrypted_buffer[i] = buffer[i];
                    break;
                }
                decrypted_buffer[i] = encrypted_buffer[i];
            }
        }

        printf("Decrypted string: %s\n", decrypted_buffer);
        memset(buffer, 0, 256);
        memset(encrypted_buffer, 0, 256);
        memset(decrypted_buffer, 0, 256);
    }

    close(newsockfd);
    close(sockfd);
    return 0;
}