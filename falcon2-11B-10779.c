//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define MAX_BAGS 1000
#define MAX_TAGS 1000
#define MAX_TEXT 1000

typedef struct {
    int id;
    char text[MAX_TEXT];
} Tag;

typedef struct {
    int id;
    int num_tags;
    Tag tags[MAX_TAGS];
} Bag;

Bag create_bag() {
    Bag bag;
    bag.id = -1;
    bag.num_tags = 0;
    return bag;
}

void add_tag(Bag* bag, const char* text) {
    if (bag->num_tags == MAX_TAGS) {
        printf("Bag full!\n");
        return;
    }

    Tag tag = {0};
    strcpy(tag.text, text);
    bag->tags[bag->num_tags] = tag;
    bag->num_tags++;
}

void print_tags(Bag bag) {
    for (int i = 0; i < bag.num_tags; i++) {
        printf("Tag %d: %s\n", i+1, bag.tags[i].text);
    }
}

void remove_tag(Bag* bag, int index) {
    if (index < 0 || index >= bag->num_tags) {
        printf("Tag not found!\n");
        return;
    }

    for (int i = index; i < bag->num_tags-1; i++) {
        bag->tags[i] = bag->tags[i+1];
    }
    bag->num_tags--;
}

void remove_bag(Bag* bag) {
    for (int i = 0; i < bag->num_tags; i++) {
        free(bag->tags[i].text);
    }
    free(bag->tags);
    bag->num_tags = 0;
}

void end(void) {
    printf("Simulation ended.\n");
    exit(0);
}

int main() {
    Bag bag = create_bag();
    add_tag(&bag, "Hello, World!");
    print_tags(bag);
    remove_tag(&bag, 0);
    print_tags(bag);
    remove_bag(&bag);
    end();

    return 0;
}