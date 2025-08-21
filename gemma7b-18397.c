//Gemma-7B DATASET v1.0 Category: Firewall ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <netdb.h>

int main() {
    int sockfd, newsockfd, pid, yes = 1, flag = 0;
    char buffer[1024], filename[256], command[256];
    struct sockaddr_in server_addr, client_addr;
    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0) {
        perror("Error opening socket");
        exit(1);
    }
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }
    while (yes) {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            continue;
        }
        pid = fork();
        if (pid < 0) {
            perror("Error forking");
            close(newsockfd);
            continue;
        }
        if (pid == 0) {
            close(sockfd);
            flag = 0;
            while (!flag) {
                memset(buffer, 0, 1024);
                recv(newsockfd, buffer, 1024, 0);
                strcpy(command, buffer);
                if (strcmp(command, "exit") == 0) {
                    flag = 1;
                } else if (strcmp(command, "file") == 0) {
                    memset(filename, 0, 256);
                    recv(newsockfd, filename, 256, 0);
                    FILE *fp = fopen(filename, "r");
                    if (fp) {
                        while (!feof(fp)) {
                            memset(buffer, 0, 1024);
                            fread(buffer, 1, 1024, fp);
                            send(newsockfd, buffer, 1024, 0);
                        }
                        fclose(fp);
                    } else {
                        send(newsockfd, "Error opening file", 24, 0);
                    }
                }
            }
            exit(0);
        } else if (pid > 0) {
            close(newsockfd);
        }
    }
    close(sockfd);
    return 0;
}