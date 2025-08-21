//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define TRUE   1
#define FALSE  0
#define PORT 8080
#define BACKLOG 10
#define MAX_COMMAND_LENGTH 1024

void sigchld_handler(int s)
{
    while(waitpid(-1, NULL, WNOHANG) > 0);
}

int main(int argc, char *argv[])
{
    int listener, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // create socket
    if ((listener = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // set options on the socket
    if (setsockopt(listener, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // fill in address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // bind the address to the socket
    if (bind(listener, (struct sockaddr *)&address, sizeof(address))<0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // listen for incoming connections
    if (listen(listener, BACKLOG)<0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while(TRUE) {
        // accept a new connection
        if ((new_socket = accept(listener, (struct sockaddr *)&address, (socklen_t*)&addrlen))<0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // fork a new process to handle the connection
        pid_t childpid = fork();

        if (childpid == -1) {
            perror("fork");
            exit(EXIT_FAILURE);
        } else if (childpid > 0) {
            // parent process
            close(new_socket);
        } else {
            // child process
            close(listener);

            // set up signal handler for child processes
            signal(SIGCHLD, sigchld_handler);

            // read command from client
            char command[MAX_COMMAND_LENGTH];
            int bytes_received = recv(new_socket, command, MAX_COMMAND_LENGTH, 0);

            if (bytes_received <= 0) {
                close(new_socket);
                exit(EXIT_FAILURE);
            }

            // execute command
            system(command);

            // send response back to client
            char response[MAX_COMMAND_LENGTH];
            sprintf(response, "Command executed successfully.\n");

            send(new_socket, response, strlen(response), 0);

            // close socket and exit
            close(new_socket);
            exit(EXIT_SUCCESS);
        }
    }

    return 0;
}