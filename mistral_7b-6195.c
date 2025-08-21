//MISTRAL-7B DATASET v1.0 Category: Fitness Tracker ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <time.h>
#include <sys/time.h>

#define STEPS_PER_MINUTE 2000
#define SLEEP_INTERVAL 60000
#define MAX_STEP_COUNT 10000

typedef struct {
    int steps;
    int calories;
    char name[50];
    struct timespec sleep_time;
} User;

void read_file(char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    struct stat st;
    fstat(fd, &st);
    void *mmaped_data = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    close(fd);

    User *user = (User *) mmaped_data;
    printf("Welcome back, %s!\n", user->name);
    printf("Your last recorded steps: %d\n", user->steps);
    printf("Calories burned: %d\n", user->calories);
    munmap(mmaped_data, st.st_size);
}

void write_file(char *filename, User user) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    if (write(fd, &user, sizeof(User)) != sizeof(User)) {
        perror("Error writing to file");
        exit(EXIT_FAILURE);
    }

    close(fd);
    printf("Successfully saved your data!\n");
}

void calculate_calories(int steps) {
    int calories = steps * 0.2;
    printf("Calories burned: %d\n", calories);
}

int main() {
    char filename[50];
    strcpy(filename, "user_data.bin");

    User current_user;
    strcpy(current_user.name, "John Doe");

    while (1) {
        getchar();
        struct timespec current_time;
        clock_gettime(CLOCK_MONOTONIC, &current_time);
        current_user.sleep_time = current_time;

        int steps = 0;
        while (steps < MAX_STEP_COUNT) {
            usleep(SLEEP_INTERVAL);
            clock_gettime(CLOCK_MONOTONIC, &current_time);
            steps++;
            int elapsed_seconds = current_time.tv_sec - current_user.sleep_time.tv_sec;
            int elapsed_minutes = elapsed_seconds / 60;

            if (elapsed_minutes >= 1 && steps % (STEPS_PER_MINUTE * elapsed_minutes) == 0) {
                calculate_calories(steps);
                read_file(filename);
                write_file(filename, current_user);
                steps = 0;
            }
        }

        read_file(filename);
        write_file(filename, current_user);
    }

    return 0;
}