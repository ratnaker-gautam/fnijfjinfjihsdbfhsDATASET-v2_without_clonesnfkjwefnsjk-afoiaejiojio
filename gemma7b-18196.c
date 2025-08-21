//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40

typedef struct invader {
    int x;
    int y;
    int direction;
    struct invader* next;
} invader;

invader* create_invader(int x, int y) {
    invader* new_invader = malloc(sizeof(invader));
    new_invader->x = x;
    new_invader->y = y;
    new_invader->direction = 1;
    new_invader->next = NULL;
    return new_invader;
}

void move_invaders(invader* head) {
    invader* current = head;
    while (current) {
        switch (current->direction) {
            case 1:
                current->x++;
                break;
            case 2:
                current->x--;
                break;
            case 3:
                current->y++;
                break;
            case 4:
                current->y--;
                break;
        }

        if (current->x >= WIDTH - 1) {
            current->direction = 2;
        } else if (current->x <= 0) {
            current->direction = 1;
        }

        if (current->y >= HEIGHT - 1) {
            current->direction = 4;
        } else if (current->y <= 0) {
            current->direction = 3;
        }

        current = current->next;
    }
}

int main() {
    invader* head = create_invader(0, 0);
    head->next = create_invader(1, 0);
    head->next->next = create_invader(2, 0);

    for (int i = 0; i < 100; i++) {
        move_invaders(head);
        system("clear");
        draw_invaders(head);
        sleep(0.1);
    }

    return 0;
}

void draw_invaders(invader* head) {
    invader* current = head;
    while (current) {
        printf("o ");
        current = current->next;
    }
    printf("\n");
}