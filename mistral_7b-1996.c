//MISTRAL-7B DATASET v1.0 Category: Building a POP3 Client ; Style: ephemeral
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 110
#define BUFFER_SIZE 1024
#define USER_AGENT "Pop3EphemeralClient/1.0"

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char **argv) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int read_size;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <username>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
        die("Invalid hostname");
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        die("Failed to create socket");
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        die("Connection failed");
    }

    printf("+ OK [%s]\r\n", USER_AGENT);
    write(sockfd, "+ OK [", strlen("+ OK ["));
    write(sockfd, USER_AGENT, strlen(USER_AGENT));
    write(sockfd, "]\r\n", 3);

    write(sockfd, "USER ", strlen("USER "));
    write(sockfd, argv[2], strlen(argv[2]));
    write(sockfd, "\r\n", 2);

    read_size = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (strstr(buffer, "+ OK") == NULL) {
        fprintf(stderr, "Authentication failed\n");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    write(sockfd, "PASS ", strlen("PASS "));
    write(sockfd, getpass("Enter password: "), strlen(getpass("Enter password: ")));
    write(sockfd, "\r\n", 2);

    while (1) {
        read_size = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (read_size <= 0) {
            break;
        }

        printf("%s", buffer);

        if (strstr(buffer, "+ OK") != NULL) {
            if (strstr(buffer, "LIST") != NULL) {
                int msg_index = 1;
                char msg_num[10];

                while (1) {
                    read_size = recv(sockfd, buffer, BUFFER_SIZE, 0);
                    if (read_size <= 0) {
                        break;
                    }

                    if (sscanf(buffer, "%s %s", msg_num, buffer) == 2) {
                        printf("%d: %s\n", msg_index++, buffer);
                    }
                }
            } else if (strstr(buffer, "RETR") != NULL) {
                int msg_index = atoi(strtok(buffer, " " + 10 * (sizeof(char) + 1)));
                read_size = recv(sockfd, buffer, BUFFER_SIZE, 0);

                printf("\r\nMessage %d:\r\n", msg_index);
                write(STDOUT_FILENO, buffer, read_size);
            }
        }
    }

    close(sockfd);

    return EXIT_SUCCESS;
}