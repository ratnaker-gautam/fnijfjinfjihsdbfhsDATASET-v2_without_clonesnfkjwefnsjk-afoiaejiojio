//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>
#include <errno.h>

#define PORT 5000
#define MAXDATASIZE 512

void usage(void) {
    printf("Usage: database <num_processes>\n");
    exit(1);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        usage();
    }

    int num_processes = atoi(argv[1]);

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        fprintf(stderr, "Error: Failed to create socket\n");
        exit(1);
    }

    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        fprintf(stderr, "Error: Failed to bind socket\n");
        exit(1);
    }

    listen(sock, 5);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            fprintf(stderr, "Error: Failed to accept connection\n");
            exit(1);
        }

        pid_t pid = fork();
        if (pid < 0) {
            fprintf(stderr, "Error: Failed to fork\n");
            exit(1);
        } else if (pid == 0) {
            close(sock);
            db_process(client_sock);
            exit(0);
        } else {
            close(client_sock);
            wait(NULL);
        }
    }

    return 0;
}

void db_process(int client_sock) {
    char buffer[MAXDATASIZE];
    memset(buffer, 0, MAXDATASIZE);

    char *line = NULL;
    ssize_t len;

    while ((len = recv(client_sock, buffer, MAXDATASIZE, 0)) > 0) {
        line = strtok(buffer, "\n");
        while (line!= NULL) {
            if (strcmp(line, "QUERY") == 0) {
                int query_type = atoi(strtok(NULL, "\n"));
                if (query_type == 1) {
                    char query[MAXDATASIZE];
                    memset(query, 0, MAXDATASIZE);
                    while ((len = recv(client_sock, query, MAXDATASIZE, 0)) > 0) {
                        query[len] = '\0';
                        printf("Query: %s\n", query);
                    }
                    printf("Result: %s\n", query);
                } else if (query_type == 2) {
                    char data[MAXDATASIZE];
                    memset(data, 0, MAXDATASIZE);
                    while ((len = recv(client_sock, data, MAXDATASIZE, 0)) > 0) {
                        data[len] = '\0';
                        printf("Data: %s\n", data);
                    }
                    printf("Result: %s\n", data);
                } else {
                    printf("Invalid query type\n");
                }
            } else {
                printf("Invalid command\n");
            }
            line = strtok(NULL, "\n");
        }
    }

    close(client_sock);
    exit(0);
}