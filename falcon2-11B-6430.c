//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <signal.h>
#include <errno.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <time.h>
#include <pthread.h>

#define BUFFER_SIZE 1024
#define USR1_SIGNAL 10
#define USR2_SIGNAL 20
#define TIMEOUT_SEC 5
#define LED_PIN 12

static int g_fd;
static int g_mode;
static int g_log_fd;
static int g_log_mode;

static int open_serial()
{
    int ret = 0;
    struct termios options;

    g_fd = open("/dev/ttyUSB0", O_RDWR | O_NOCTTY | O_NONBLOCK);
    if (g_fd < 0) {
        perror("open_serial");
        return -1;
    }

    if (tcgetattr(g_fd, &options)!= 0) {
        perror("tcgetattr");
        return -1;
    }

    cfmakeraw(&options);
    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;
    options.c_lflag &= ~ICANON;
    options.c_lflag &= ~ECHO;
    options.c_lflag &= ~ISIG;
    options.c_oflag &= ~OPOST;

    if (tcsetattr(g_fd, TCSANOW, &options)!= 0) {
        perror("tcsetattr");
        return -1;
    }

    return 0;
}

static void close_serial()
{
    if (g_fd!= -1) {
        close(g_fd);
        g_fd = -1;
    }
}

static void log_message(const char* msg)
{
    int ret = write(g_log_fd, msg, strlen(msg));
    if (ret < 0) {
        perror("write");
    }
}

static void handle_signal(int signo)
{
    switch (signo) {
        case USR1_SIGNAL:
            log_message("Received USR1\n");
            break;
        case USR2_SIGNAL:
            log_message("Received USR2\n");
            break;
        default:
            log_message("Received unknown signal\n");
            break;
    }
}

static void handle_log(const char* msg)
{
    log_message(msg);
}

static void start_log(const char* log_file)
{
    int log_fd = open(log_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (log_fd < 0) {
        perror("start_log");
        return;
    }

    g_log_fd = log_fd;
    g_log_mode = O_WRONLY | O_CREAT | O_APPEND;

    log_message("Log started\n");
}

static void stop_log()
{
    close(g_log_fd);
    g_log_fd = -1;
}

static void* serial_thread(void* arg)
{
    int status = 0;
    char buffer[BUFFER_SIZE];

    while (1) {
        int ret = read(g_fd, buffer, BUFFER_SIZE);
        if (ret < 0) {
            perror("read");
            break;
        }

        buffer[ret] = '\0';
        if (strncmp(buffer, "led on", 6) == 0) {
            write(STDOUT_FILENO, "LED on\n", 9);
        } else if (strncmp(buffer, "led off", 6) == 0) {
            write(STDOUT_FILENO, "LED off\n", 8);
        } else if (strncmp(buffer, "log start", 8) == 0) {
            start_log("log.txt");
        } else if (strncmp(buffer, "log stop", 8) == 0) {
            stop_log();
        } else if (strncmp(buffer, "log", 4) == 0) {
            handle_log(buffer);
        } else if (strncmp(buffer, "signal", 7) == 0) {
            int signal;
            sscanf(buffer, "signal %d", &signal);
            handle_signal(signal);
        } else {
            log_message("Received unknown command\n");
        }
    }

    status = pthread_join(pthread_self(), &status);
    if (status!= 0) {
        log_message("pthread_join failed\n");
    }

    return NULL;
}

static void handle_signal_handler(int signo)
{
    struct sigaction action;

    action.sa_handler = handle_signal;
    action.sa_flags = SA_RESTART;
    sigfillset(&action.sa_mask);
    action.sa_restorer = NULL;

    if (sigaction(signo, &action, NULL) == -1) {
        perror("sigaction");
    }
}

static void start_signal_handler()
{
    struct sigaction action;

    action.sa_handler = handle_signal;
    action.sa_flags = SA_RESTART;
    sigfillset(&action.sa_mask);
    action.sa_restorer = NULL;

    if (sigaction(SIGUSR1, &action, NULL) == -1) {
        perror("start_signal_handler");
    }

    if (sigaction(SIGUSR2, &action, NULL) == -1) {
        perror("start_signal_handler");
    }
}

static void handle_usr1()
{
    start_log("log.txt");
}

static void handle_usr2()
{
    stop_log();
}

int main()
{
    if (open_serial()!= 0) {
        return -1;
    }

    start_signal_handler();

    pthread_t thread;
    if (pthread_create(&thread, NULL, serial_thread, NULL)!= 0) {
        log_message("pthread_create failed\n");
        return -1;
    }

    int sig;
    while (1) {
        sig = wait(&sig);
        if (sig < 0) {
            perror("wait");
            break;
        }

        if (sig == SIGUSR1) {
            handle_usr1();
        } else if (sig == SIGUSR2) {
            handle_usr2();
        }
    }

    close_serial();

    return 0;
}