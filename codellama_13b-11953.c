//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define POP3_PORT 110
#define POP3_BUF_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <server> <username>\n", argv[0]);
        return 1;
    }

    char *server = argv[1];
    char *username = argv[2];
    int sockfd;
    struct sockaddr_in server_addr;
    char buf[POP3_BUF_SIZE];
    int n;

    /* Create a socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    /* Connect to the POP3 server */
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr(server);
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    /* Send the USER command */
    snprintf(buf, POP3_BUF_SIZE, "USER %s\r\n", username);
    if (write(sockfd, buf, strlen(buf)) < 0) {
        perror("write");
        return 1;
    }

    /* Read the response */
    n = read(sockfd, buf, POP3_BUF_SIZE);
    if (n < 0) {
        perror("read");
        return 1;
    }
    buf[n] = '\0';

    /* Check if the response is +OK */
    if (strstr(buf, "+OK") == NULL) {
        printf("Failed to authenticate with the POP3 server\n");
        return 1;
    }

    /* Send the STAT command */
    snprintf(buf, POP3_BUF_SIZE, "STAT\r\n");
    if (write(sockfd, buf, strlen(buf)) < 0) {
        perror("write");
        return 1;
    }

    /* Read the response */
    n = read(sockfd, buf, POP3_BUF_SIZE);
    if (n < 0) {
        perror("read");
        return 1;
    }
    buf[n] = '\0';

    /* Check if the response is +OK */
    if (strstr(buf, "+OK") == NULL) {
        printf("Failed to retrieve the mailbox statistics\n");
        return 1;
    }

    /* Extract the number of messages */
    char *ptr = strchr(buf, ' ');
    if (ptr == NULL) {
        printf("Invalid response format\n");
        return 1;
    }
    ptr++;
    int num_messages = atoi(ptr);

    /* Print the number of messages */
    printf("Number of messages: %d\n", num_messages);

    /* Send the QUIT command */
    snprintf(buf, POP3_BUF_SIZE, "QUIT\r\n");
    if (write(sockfd, buf, strlen(buf)) < 0) {
        perror("write");
        return 1;
    }

    /* Read the response */
    n = read(sockfd, buf, POP3_BUF_SIZE);
    if (n < 0) {
        perror("read");
        return 1;
    }
    buf[n] = '\0';

    /* Check if the response is +OK */
    if (strstr(buf, "+OK") == NULL) {
        printf("Failed to quit the POP3 session\n");
        return 1;
    }

    /* Close the socket */
    close(sockfd);

    return 0;
}