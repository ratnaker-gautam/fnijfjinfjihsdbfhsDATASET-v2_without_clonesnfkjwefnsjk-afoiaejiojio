//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/resource.h>

#define MAX_PLAYERS 10

int main(int argc, char *argv[]) {
    int player_count = 0;
    int player_pids[MAX_PLAYERS];
    int status;
    int opt = 0;
    struct rusage usage;

    while ((opt = getopt(argc, argv, "h"))!= -1) {
        switch (opt) {
            case 'h':
                printf("Usage: %s [-h]\n", argv[0]);
                return 0;
            default:
                printf("Invalid option: -%c\n", optopt);
                return 1;
        }
    }

    for (int i = 1; i < argc; i++) {
        if (player_count >= MAX_PLAYERS) {
            printf("Maximum number of players reached.\n");
            return 1;
        }
        player_pids[player_count] = fork();
        if (player_pids[player_count] == 0) {
            execlp(argv[i], argv[i], NULL);
            perror("execlp");
            exit(1);
        } else if (player_pids[player_count] == -1) {
            printf("Fork failed.\n");
            return 1;
        }
        player_count++;
    }

    for (int i = 0; i < player_count; i++) {
        waitpid(player_pids[i], &status, 0);
    }

    printf("All players have finished.\n");

    return 0;
}