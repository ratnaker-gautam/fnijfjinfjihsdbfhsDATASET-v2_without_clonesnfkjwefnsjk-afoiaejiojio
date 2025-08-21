//Falcon2-11B DATASET v1.0 Category: System event logger ; Style: lively
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <fcntl.h>
#include <sys/stat.h>

void sig_handler(int signum) {
    char* signal_name;
    switch(signum) {
        case SIGCHLD:
            signal_name = "SIGCHLD";
            break;
        case SIGINT:
            signal_name = "SIGINT";
            break;
        case SIGQUIT:
            signal_name = "SIGQUIT";
            break;
        case SIGILL:
            signal_name = "SIGILL";
            break;
        case SIGFPE:
            signal_name = "SIGFPE";
            break;
        case SIGKILL:
            signal_name = "SIGKILL";
            break;
        case SIGBUS:
            signal_name = "SIGBUS";
            break;
        case SIGSEGV:
            signal_name = "SIGSEGV";
            break;
        case SIGSYS:
            signal_name = "SIGSYS";
            break;
        case SIGPIPE:
            signal_name = "SIGPIPE";
            break;
        default:
            signal_name = "UNKNOWN";
            break;
    }
    printf("Received %s\n", signal_name);
}

int main() {
    signal(SIGCHLD, sig_handler);
    signal(SIGINT, sig_handler);
    signal(SIGQUIT, sig_handler);
    signal(SIGILL, sig_handler);
    signal(SIGFPE, sig_handler);
    signal(SIGKILL, sig_handler);
    signal(SIGBUS, sig_handler);
    signal(SIGSEGV, sig_handler);
    signal(SIGSYS, sig_handler);
    signal(SIGPIPE, sig_handler);

    while(1) {
        sleep(1);
    }

    return 0;
}