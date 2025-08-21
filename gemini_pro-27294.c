//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STEPS 10000

typedef struct {
    char name[20];
    int steps[MAX_STEPS];
    int count;
} User;

User users[10];
int user_count = 0;

void add_user(char *name) {
    strcpy(users[user_count].name, name);
    users[user_count].count = 0;
    user_count++;
}

void add_steps(char *name, int steps) {
    int i;
    for (i = 0; i < user_count; i++) {
        if (strcmp(users[i].name, name) == 0) {
            users[i].steps[users[i].count++] = steps;
            break;
        }
    }
}

void print_user(char *name) {
    int i;
    for (i = 0; i < user_count; i++) {
        if (strcmp(users[i].name, name) == 0) {
            printf("%s: ", users[i].name);
            for (int j = 0; j < users[i].count; j++) {
                printf("%d ", users[i].steps[j]);
            }
            printf("\n");
            break;
        }
    }
}

int main() {
    add_user("Alice");
    add_user("Bob");
    add_user("Carol");

    add_steps("Alice", 1000);
    add_steps("Alice", 2000);
    add_steps("Bob", 1500);
    add_steps("Carol", 2500);

    print_user("Alice");
    print_user("Bob");
    print_user("Carol");

    return 0;
}