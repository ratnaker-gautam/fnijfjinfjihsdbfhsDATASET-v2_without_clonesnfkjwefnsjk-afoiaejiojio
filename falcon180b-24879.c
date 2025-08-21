//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <time.h>

//Defining the structure for the message queue
struct msgbuf {
    long mtype;
    char mtext[100];
};

int main() {
    int fd;
    struct msgbuf msg;
    char *ptr;

    //Opening the message queue
    fd = open("/dev/ptmx", O_RDWR);

    if(fd == -1) {
        perror("Error opening the message queue");
        exit(1);
    }

    //Creating the message
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello, World!");

    //Sending the message
    if(msgsnd(fd, &msg, strlen(msg.mtext)+sizeof(long), 0) == -1) {
        perror("Error sending the message");
        exit(1);
    }

    //Receiving the message
    if(msgrcv(fd, &msg, strlen(msg.mtext)+sizeof(long), 1, 0) == -1) {
        perror("Error receiving the message");
        exit(1);
    }

    //Printing the message
    ptr = msg.mtext;
    while(*ptr!= '\0') {
        printf("%c", *ptr);
        ptr++;
    }

    close(fd);
    return 0;
}