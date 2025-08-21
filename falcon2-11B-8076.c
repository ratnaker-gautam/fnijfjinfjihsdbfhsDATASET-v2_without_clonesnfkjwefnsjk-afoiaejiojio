//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/select.h>
#include <sys/time.h>

int main()
{
    int sockfd, portno, n, pid, c;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[1024];

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error in creating socket\n");
        return -1;
    }

    // configure socket
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(5000);

    // bind socket to a port
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error in binding to port\n");
        return -1;
    }

    // listen for incoming connections
    listen(sockfd, 3);
    printf("Chat server is running on port 5000\n");

    // accept incoming connections
    while (1) {
        clilen = sizeof(cli_addr);
        pid = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (pid < 0) {
            printf("Error in accepting connection\n");
            continue;
        }

        // fork a child process to handle the connection
        n = fork();
        if (n < 0) {
            printf("Error in forking\n");
            return -1;
        }

        // handle the connection in child process
        if (n == 0) {
            // close parent socket
            close(sockfd);

            // handle client connection
            while (1) {
                n = read(0, buffer, sizeof(buffer));
                if (n <= 0) {
                    break;
                }
                write(1, buffer, n);
            }
            printf("Connection with PID %d closed\n", getpid());
            exit(0);
        }

        // handle the connection in parent process
        else {
            // close child socket
            close(pid);
            printf("Connection with PID %d accepted\n", getpid());
        }
    }

    return 0;
}