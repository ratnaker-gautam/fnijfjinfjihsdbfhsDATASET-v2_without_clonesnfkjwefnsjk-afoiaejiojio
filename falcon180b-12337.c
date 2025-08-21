//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: mathematical
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#define N 20

struct item {
    int id;
    float price;
    int bid;
};

void read_item(struct item *item) {
    printf("Enter item ID: ");
    scanf("%d", &item->id);
    printf("Enter item price: ");
    scanf("%f", &item->price);
    printf("Enter starting bid: ");
    scanf("%d", &item->bid);
}

void display_item(struct item *item) {
    printf("ID: %d\n", item->id);
    printf("Price: %f\n", item->price);
    printf("Bid: %d\n", item->bid);
}

void read_bid(struct item *item, int *bid) {
    printf("Enter your bid for item %d: ", item->id);
    scanf("%d", bid);
}

int compare_bid(const void *a, const void *b) {
    int *x = (int *)a;
    int *y = (int *)b;
    return (*y - *x);
}

void auction(struct item *item, int *bid, int *winner_bid) {
    for (int i = 0; i < N; i++) {
        printf("Round %d\n", i + 1);
        for (int j = 0; j < N; j++) {
            if (i == j) {
                printf("You bid: %d\n", (*bid));
            } else {
                printf("Bidder %d bids: %d\n", j + 1, (*(bid + j)));
            }
        }
        qsort(bid, N, sizeof(int), compare_bid);
        printf("Current highest bid: %d\n", (*(bid + N - 1)));
        if ((*(bid + N - 1)) > item->price) {
            (*winner_bid) = (*(bid + N - 1));
            printf("Winner: Bidder %d with bid %d\n", N - 1, (*winner_bid));
            break;
        }
    }
}

int main() {
    struct item item;
    int bid[N];
    int winner_bid;
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        bid[i] = rand() % 100;
    }
    for (int i = 0; i < N; i++) {
        read_item(&item);
        auction(&item, bid, &winner_bid);
        printf("\n");
    }
    return 0;
}