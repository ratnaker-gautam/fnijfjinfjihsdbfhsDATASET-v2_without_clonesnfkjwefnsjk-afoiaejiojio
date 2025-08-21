//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define STEP_COUNT 100
#define STEP_WIDTH 10
#define STEP_HEIGHT 5

typedef struct {
    char *from;
    char *to;
    char *subject;
    char *body;
} Email;

Email emails[STEP_COUNT];
int current_step = 0;

void init_emails() {
    int i;
    for (i = 0; i < STEP_COUNT; i++) {
        emails[i].from = "m.c.escher@example.com";
        emails[i].to = "you@example.com";
        emails[i].subject = "Hello from the never-ending staircase!";
        emails[i].body = "I hope you're enjoying the view from the top of the staircase. It's a beautiful day today, isn't it?";
    }
}

void print_email() {
    int i = current_step;
    printf("Email from: %s\n", emails[i].from);
    printf("Email to: %s\n", emails[i].to);
    printf("Email subject: %s\n", emails[i].subject);
    printf("Email body: %s\n", emails[i].body);
}

void move_down() {
    current_step++;
    if (current_step >= STEP_COUNT) {
        current_step = 0;
    }
}

int main() {
    srand(time(NULL));
    init_emails();

    while (1) {
        print_email();
        move_down();
    }

    return 0;
}