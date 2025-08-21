//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_FORTUNES 32

typedef struct {
    char fortune[80];
} Fortune;

Fortune fortunes[MAX_FORTUNES] = {
    {"You will find true love soon."},
    {"A great opportunity is coming your way."},
    {"You will have good luck in your future endeavors."},
    {"You will have a successful career."},
    {"You will travel to exotic places."},
    {"You will have a happy family life."},
    {"You will overcome your challenges."},
    {"You will have a long and healthy life."},
    {"You will be financially prosperous."},
    {"You will find inner peace and happiness."},
    {"You will have many loyal friends."},
    {"You will achieve your dreams."},
    {"You will have a positive impact on the world."},
    {"You will have a fulfilling and purposeful life."},
    {"You will be remembered fondly by those who know you."},
    {"You will have a comfortable and secure future."},
    {"You will have a creative and fulfilling career."},
    {"You will have a loving and supportive partner."},
    {"You will have a joyful and adventurous life."},
    {"You will have a peaceful and contented life."},
    {"You will have a successful and rewarding career."},
    {"You will have a happy and fulfilling life."},
    {"You will have a meaningful and purposeful life."},
    {"You will have a harmonious and balanced life."},
    {"You will have a blessed and abundant life."},
    {"You will have a prosperous and thriving life."},
    {"You will have a successful and fruitful life."},
    {"You will have a blessed and joyful life."},
    {"You will have a happy and prosperous life."},
    {"You will have a successful and satisfying life."},
    {"You will have a happy and fulfilling life."},
    {"You will have a prosperous and joyful life."},
    {"You will have a happy and meaningful life."},
    {"You will have a successful and joyful life."}
};

void generate_fortune(Fortune* fortune) {
    int index = rand() % MAX_FORTUNES;
    strcpy(fortune->fortune, fortunes[index].fortune);
}

int main() {
    srand(time(NULL));
    Fortune fortune;
    generate_fortune(&fortune);
    printf("Your fortune: %s\n", fortune.fortune);
    return 0;
}