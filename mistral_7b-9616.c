//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BEAN_BAG_SIZE 100
#define MAX_BEANS 500
#define MIN_BEANS 0

typedef struct {
    int beans;
} bean_bag_t;

void magical_event(bean_bag_t* bag) {
    switch(rand() % 3) {
        case 0:
            bag->beans *= 2;
            printf("\nBwa-ha-ha! Your beans have multiplied!\n");
            break;
        case 1:
            bag->beans--;
            printf("\nMuh-hah-hah! A bean has disappeared!\n");
            break;
        case 2:
            bag->beans += rand() % 10 + 1;
            printf("\nHee-hee-hee! Some beans have mysteriously appeared!\n");
            break;
    }
}

int main() {
    srand(time(NULL));
    bean_bag_t bean_bag;
    int beans_counted = 0;

    printf("\nWelcome, dear visitor, to Bernardo the Magnificent Bean Counter's humble abode!\n");
    printf("Here, we shall embark on a magical journey to count the number of beans in a most enchanted bean bag.\n");

    bean_bag.beans = 0;

    do {
        printf("\nNow, let us begin the count. Beans, one, two...\n");
        magical_event(&bean_bag);
        beans_counted += bean_bag.beans;
        printf("...%d beans. Total count: %d.\n", bean_bag.beans, beans_counted);
    } while (bean_bag.beans > 0 && beans_counted < MAX_BEANS);

    printf("\nHee-hee-hee! What a fun adventure that was! And look at that, we have counted exactly %d beans!\n", beans_counted);

    return 0;
}