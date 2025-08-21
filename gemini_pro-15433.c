//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SURVIVORS 100
#define MAX_NAME_LEN 20

typedef struct survivor {
    char name[MAX_NAME_LEN];
    int health;
    int ammo;
    int food;
    int water;
} survivor_t;

typedef struct group {
    survivor_t *survivors;
    int num_survivors;
    int max_survivors;
} group_t;

group_t *create_group(int max_survivors) {
    group_t *group = malloc(sizeof(group_t));
    if (group == NULL) {
        return NULL;
    }

    group->survivors = malloc(sizeof(survivor_t) * max_survivors);
    if (group->survivors == NULL) {
        free(group);
        return NULL;
    }

    group->num_survivors = 0;
    group->max_survivors = max_survivors;

    return group;
}

void destroy_group(group_t *group) {
    free(group->survivors);
    free(group);
}

int add_survivor(group_t *group, survivor_t *survivor) {
    if (group->num_survivors == group->max_survivors) {
        return -1;
    }

    group->survivors[group->num_survivors++] = *survivor;

    return 0;
}

int remove_survivor(group_t *group, int index) {
    if (index < 0 || index >= group->num_survivors) {
        return -1;
    }

    memmove(&group->survivors[index], &group->survivors[index + 1],
            sizeof(survivor_t) * (group->num_survivors - index - 1));
    group->num_survivors--;

    return 0;
}

void print_group(group_t *group) {
    for (int i = 0; i < group->num_survivors; i++) {
        printf("%s\n", group->survivors[i].name);
    }
}

int main() {
    group_t *group = create_group(MAX_SURVIVORS);
    if (group == NULL) {
        return EXIT_FAILURE;
    }

    survivor_t survivor1 = {"John", 100, 50, 100, 100};
    survivor_t survivor2 = {"Mary", 100, 50, 100, 100};
    survivor_t survivor3 = {"Bob", 100, 50, 100, 100};

    add_survivor(group, &survivor1);
    add_survivor(group, &survivor2);
    add_survivor(group, &survivor3);

    print_group(group);

    remove_survivor(group, 1);

    print_group(group);

    destroy_group(group);

    return EXIT_SUCCESS;
}