//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RATINGS 10000
#define MAX_MOVIES 1000
#define MAX_NAME_LENGTH 100

struct movie {
    char name[MAX_NAME_LENGTH];
    int rating;
    struct movie *next;
};

struct hash_node {
    struct movie *movie;
    struct hash_node *next;
};

struct hash_table {
    struct hash_node *nodes[MAX_RATINGS];
};

int hash(int rating) {
    return rating % MAX_RATINGS;
}

void add_movie(struct hash_table *table, char *name, int rating) {
    struct movie *new_movie = malloc(sizeof(struct movie));
    strcpy(new_movie->name, name);
    new_movie->rating = rating;
    new_movie->next = NULL;

    struct hash_node *new_node = malloc(sizeof(struct hash_node));
    new_node->movie = new_movie;
    new_node->next = table->nodes[hash(rating)];
    table->nodes[hash(rating)] = new_node;
}

void print_movies(struct hash_table *table, int start_rating, int end_rating) {
    printf("Movies with ratings between %d and %d:\n", start_rating, end_rating);
    struct hash_node *current_node = table->nodes[hash(start_rating)];

    while (current_node != NULL && current_node->movie->rating >= start_rating) {
        printf("%s - %d\n", current_node->movie->name, current_node->movie->rating);
        current_node = current_node->next;
    }

    for (int i = start_rating + 1; i <= end_rating; i++) {
        current_node = table->nodes[hash(i)];

        while (current_node != NULL) {
            printf("%s - %d\n", current_node->movie->name, current_node->movie->rating);
            current_node = current_node->next;
        }
    }
}

int main() {
    struct hash_table table;
    memset(table.nodes, 0, sizeof(table.nodes));

    add_movie(&table, "The Shawshank Redemption", 9);
    add_movie(&table, "The Godfather", 10);
    add_movie(&table, "The Dark Knight", 9);
    add_movie(&table, "12 Angry Men", 10);
    add_movie(&table, "Schindler's List", 8);
    add_movie(&table, "The Lord of the Rings: The Return of the King", 10);
    add_movie(&table, "Pulp Fiction", 9);
    add_movie(&table, "Fight Club", 8);
    add_movie(&table, "The Matrix", 9);

    print_movies(&table, 7, 10);
    print_movies(&table, 8, 8);

    return 0;
}