//MISTRAL-7B DATASET v1.0 Category: Building a POP3 Client ; Style: automated
#include <arpa/inet.h>
#include <getopt.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PORT 110
#define BUFFER_SIZE 1024
#define MAX_EMAILS 10
#define FILENAME "emails.txt"

typedef struct {
    int sockfd;
    struct sockaddr_in server_addr;
    FILE *fp;
} context_t;

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    int opt = 0;
    context_t ctx = {0};
    char hostname[256] = {0};

    while ((opt = getopt(argc, argv, "h:")) != -1) {
        if (opt == 'h') {
            strcpy(hostname, optarg);
        }
    }

    if (!hostname[0]) {
        fprintf(stderr, "Usage: %s [--host=HOSTNAME]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    if ((ctx.sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        die("socket");
    }

    memset(&ctx.server_addr, 0, sizeof(ctx.server_addr));
    ctx.server_addr.sin_family = AF_INET;
    ctx.server_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, hostname, &ctx.server_addr.sin_addr) <= 0) {
        die("inet_pton");
    }

    if (connect(ctx.sockfd, (struct sockaddr *)&ctx.server_addr, sizeof(ctx.server_addr)) < 0) {
        die("connect");
    }

    printf("Connected to POP3 server: %s:%d\n", inet_ntoa(ctx.server_addr.sin_addr), ntohs(ctx.server_addr.sin_port));

    if (!send(ctx.sockfd, "USER <your_email>\r\n", strlen("USER <your_email>\r\n"), 0) ||
        !send(ctx.sockfd, "PASS <your_password>\r\n", strlen("PASS <your_password>\r\n"), 0) ||
        !send(ctx.sockfd, "LIST\r\n", strlen("LIST\r\n"), 0)) {
        die("Failed to login");
    }

    ctx.fp = fopen(FILENAME, "w");
    if (!ctx.fp) {
        die("Failed to open file for writing");
    }

    char buffer[BUFFER_SIZE] = {0};
    int num_emails = 0;

    while (receive_line(&ctx, buffer, sizeof(buffer))) {
        if (strncmp(buffer, ".", buffer) == 0) {
            if (num_emails < MAX_EMAILS) {
                fwrite(buffer, strlen(buffer), 1, ctx.fp);
                printf("Saved email #%d: %s\n", num_emails + 1, buffer);
                num_emails++;
            } else {
                printf("Maximum number of emails reached. Skipping this email.\n");
                break;
            }
        }
    }

    fclose(ctx.fp);

    send(ctx.sockfd, "QUIT\r\n", strlen("QUIT\r\n"), 0);
    close(ctx.sockfd);

    return EXIT_SUCCESS;
}

int receive_line(context_t *ctx, char *buffer, size_t size) {
    int n = recv(ctx->sockfd, buffer, size - 1, 0);

    if (n > 0) {
        buffer[n] = '\0';
        return 1;
    }

    if (n == 0) {
        perror("Connection closed by server");
        return 0;
    }

    die("recv");
}