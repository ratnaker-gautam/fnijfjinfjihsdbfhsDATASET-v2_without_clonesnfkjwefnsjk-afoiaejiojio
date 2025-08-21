//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
} Fortune;

Fortune fortunes[MAX_FORTUNES] = {
    {"You will meet a tall, dark stranger."},
    {"A great opportunity is waiting for you."},
    {"Beware of the Ides of March."},
    {"You will receive unexpected news."},
    {"A friend in need is a friend indeed."},
    {"The future belongs to those who believe in the beauty of their dreams."},
    {"A penny saved is a penny earned."},
    {"All that glitters is not gold."},
    {"Better late than never."},
    {"Actions speak louder than words."},
    {"An apple a day keeps the doctor away."},
    {"Absence makes the heart grow fonder."},
    {"A stitch in time saves nine."},
    {"A watched pot never boils."},
    {"Beggars can't be choosers."},
    {"Birds of a feather flock together."},
    {"Curiosity killed the cat."},
    {"Don't count your chickens before they hatch."},
    {"Don't judge a book by its cover."},
    {"Easy come, easy go."},
    {"Every cloud has a silver lining."},
    {"Finders keepers, losers weepers."},
    {"Give a man a fish and you feed him for a day. Teach a man to fish and you feed him for a lifetime."},
    {"Haste makes waste."},
    {"If at first you don't succeed, try, try again."},
    {"If it ain't broke, don't fix it."},
    {"In for a penny, in for a pound."},
    {"It's always darkest before the dawn."},
    {"Knowledge is power."},
    {"Laughter is the best medicine."},
    {"Let sleeping dogs lie."},
    {"Like father, like son."},
    {"Many hands make light work."},
    {"Necessity is the mother of invention."},
    {"No pain, no gain."},
    {"One man's trash is another man's treasure."},
    {"Patience is a virtue."},
    {"Practice makes perfect."},
    {"Rome wasn't built in a day."},
    {"The early bird catches the worm."},
    {"The grass is always greener on the other side."},
    {"The squeaky wheel gets the grease."},
    {"Time flies when you're having fun."},
    {"To err is human, to forgive divine."},
    {"Two wrongs don't make a right."},
    {"When in Rome, do as the Romans do."},
    {"Where there's a will, there's a way."},
    {"You can lead a horse to water, but you can't make it drink."},
    {"You can't judge a book by its cover."},
    {"You can't make an omelette without breaking eggs."},
    {"You can't teach an old dog new tricks."},
    {"You reap what you sow."},
    {"You scratch my back and I'll scratch yours."},
    {"You snooze, you lose."}
};

int main() {
    srand(time(NULL));
    int numFortunes = rand() % MAX_FORTUNES;

    for (int i = 0; i < numFortunes; i++) {
        int fortuneIndex = rand() % MAX_FORTUNES;
        printf("%s\n", fortunes[fortuneIndex].text);
    }

    return 0;
}