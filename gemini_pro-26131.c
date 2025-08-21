//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <stdbool.h>
#include <poll.h>
#include <signal.h>
#include <sys/epoll.h>
#include <sys/signalfd.h>
#include <sys/types.h>
#include <unistd.h>

#define MAX_CARDS 5
#define MAX_DRAWS 70

struct card {
    int numbers[MAX_DRAWS];
    bool marked[MAX_DRAWS];
    int num_marked;
    bool bingo;
};

struct game {
    struct card cards[MAX_CARDS];
    int num_cards;
    int next_draw;
    int draws[MAX_DRAWS];
};

struct player {
    pthread_t thread;
    int id;
    struct game *game;
    bool has_bingo;
};

static volatile bool running = true;
static volatile bool play_on = false;
static int epoll_fd;
static int signal_fd;

void signal_handler(int signum) {
    if (signum == SIGINT) {
        running = false;
    }
}

void *player_thread(void *arg) {
    struct player *player = arg;
    struct epoll_event event;

    event.events = EPOLLIN;
    event.data.ptr = player;

    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, player->id, &event) < 0) {
        perror("epoll_ctl");
        return NULL;
    }

    while (running) {
        struct epoll_event events[MAX_CARDS];
        int num_events = epoll_wait(epoll_fd, events, MAX_CARDS, -1);

        if (num_events < 0) {
            perror("epoll_wait");
            break;
        }

        for (int i = 0; i < num_events; i++) {
            struct player *player = events[i].data.ptr;

            if (!player->has_bingo && player->game->next_draw < MAX_DRAWS) {
                int draw = player->game->draws[player->game->next_draw++];

                for (int j = 0; j < MAX_CARDS; j++) {
                    for (int k = 0; k < MAX_DRAWS; k++) {
                        if (player->game->cards[j].numbers[k] == draw) {
                            player->game->cards[j].marked[k] = true;
                            player->game->cards[j].num_marked++;

                            if (player->game->cards[j].num_marked >= 5) {
                                player->has_bingo = true;
                                play_on = false;
                            }
                        }
                    }
                }
            }
        }
    }

    if (epoll_ctl(epoll_fd, EPOLL_CTL_DEL, player->id, NULL) < 0) {
        perror("epoll_ctl");
    }

    return NULL;
}

int main(void) {
    struct sigaction action;
    struct game game;
    struct player players[MAX_CARDS];

    srand(time(NULL));

    for (int i = 0; i < MAX_CARDS; i++) {
        for (int j = 0; j < MAX_DRAWS; j++) {
            int number;

            do {
                number = rand() % 100;
            } while (game.cards[i].numbers[j] == number);

            game.cards[i].numbers[j] = number;
        }
    }

    epoll_fd = epoll_create1(0);

    if (epoll_fd < 0) {
        perror("epoll_create1");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < MAX_CARDS; i++) {
        players[i].id = i;
        players[i].game = &game;
        players[i].has_bingo = false;

        if (pthread_create(&players[i].thread, NULL, player_thread, &players[i]) != 0) {
            perror("pthread_create");
            return EXIT_FAILURE;
        }
    }

    signal_fd = signalfd(-1, &action, 0);

    if (signal_fd < 0) {
        perror("signalfd");
        return EXIT_FAILURE;
    }

    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;
    action.sa_handler = signal_handler;

    if (sigaction(SIGINT, &action, NULL) != 0) {
        perror("sigaction");
        return EXIT_FAILURE;
    }

    struct epoll_event event;

    event.events = EPOLLIN;
    event.data.fd = signal_fd;

    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, signal_fd, &event) < 0) {
        perror("epoll_ctl");
        return EXIT_FAILURE;
    }

    play_on = true;

    while (running && play_on) {
        struct epoll_event events[MAX_CARDS + 1];
        int num_events = epoll_wait(epoll_fd, events, MAX_CARDS + 1, -1);

        if (num_events < 0) {
            perror("epoll_wait");
            break;
        }

        for (int i = 0; i < num_events; i++) {
            if (events[i].data.fd == signal_fd) {
                running = false;
                break;
            } else {
                struct player *player = events[i].data.ptr;

                if (player->has_bingo) {
                    printf("Player %d has bingo!\n", player->id);
                    play_on = false;
                    break;
                }
            }
        }
    }

    for (int i = 0; i < MAX_CARDS; i++) {
        if (pthread_join(players[i].thread, NULL) != 0) {
            perror("pthread_join");
            return EXIT_FAILURE;
        }
    }

    close(signal_fd);
    close(epoll_fd);

    return EXIT_SUCCESS;
}