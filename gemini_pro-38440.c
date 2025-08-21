//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main() {
    int server_fd, new_socket, valread;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};
    char *hello = "Welcome to the Math Server!\n";

    // create a socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // set the socket options
    int enable = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &enable, sizeof(enable))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // bind the socket to the port
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // accept incoming connections
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // send a welcome message
        send(new_socket, hello, strlen(hello), 0);

        // read the incoming data
        valread = read(new_socket, buffer, 1024);

        // parse the incoming data
        char *operation = strtok(buffer, " ");
        char *operand1 = strtok(NULL, " ");
        char *operand2 = strtok(NULL, " ");

        // perform the operation
        double result;
        switch (*operation) {
            case '+':
                result = atof(operand1) + atof(operand2);
                break;
            case '-':
                result = atof(operand1) - atof(operand2);
                break;
            case '*':
                result = atof(operand1) * atof(operand2);
                break;
            case '/':
                result = atof(operand1) / atof(operand2);
                break;
            case '^':
                result = pow(atof(operand1), atof(operand2));
                break;
            case 's':
                result = sin(atof(operand1));
                break;
            case 'c':
                result = cos(atof(operand1));
                break;
            case 't':
                result = tan(atof(operand1));
                break;
            default:
                result = 0;
                break;
        }

        // send the result back to the client
        char result_str[1024];
        sprintf(result_str, "%f\n", result);
        send(new_socket, result_str, strlen(result_str), 0);

        // close the connection
        close(new_socket);
    }

    // close the server socket
    close(server_fd);

    return 0;
}