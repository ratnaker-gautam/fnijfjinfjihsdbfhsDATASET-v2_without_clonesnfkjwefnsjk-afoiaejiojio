//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: immersive
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static const char *JOBS[] = {
    "Sleep for 5 seconds",
    "Print 'Hello, world!'",
    "Execute 'ls -l'",
    "Run 'make'",
    "Compile 'main.c'",
    "Launch 'google-chrome'",
    "Open 'https://www.example.com'",
    "Send email to 'example@example.com'",
    "Backup '~/Documents'",
    "Update '~/Software'",
};

static int job_count = sizeof(JOBS) / sizeof(char *);

static void handler(int signo) {
    (void)signo;

    static int i = 0;

    if (i < job_count) {
        printf("Executing job %d: %s\n", i + 1, JOBS[i]);

        switch (i) {
            case 0:
                sleep(5);
                break;
            case 1:
                printf("Hello, world!\n");
                break;
            case 2:
                system("ls -l");
                break;
            case 3:
                system("make");
                break;
            case 4:
                system("gcc main.c");
                break;
            case 5:
                system("google-chrome");
                break;
            case 6:
                system("xdg-open https://www.example.com");
                break;
            case 7:
                system("mail example@example.com");
                break;
            case 8:
                system("rsync -a ~/Documents ~/Backup");
                break;
            case 9:
                system("apt-get update && apt-get upgrade -y");
                break;
        }

        i++;
    } else {
        printf("All jobs completed.\n");
        exit(0);
    }
}

int main(void) {
    if (signal(SIGALRM, handler) == SIG_ERR) {
        perror("signal");
        return EXIT_FAILURE;
    }

    alarm(1);

    while (1) {
        pause();
    }

    return EXIT_SUCCESS;
}