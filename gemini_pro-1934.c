//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Array of fortunes
    char *fortunes[] = {
        "A bird in the hand is worth two in the bush.",
        "A friend in need is a friend indeed.",
        "A penny saved is a penny earned.",
        "Absence makes the heart grow fonder.",
        "Actions speak louder than words.",
        "All good things must come to an end.",
        "All that glitters is not gold.",
        "An apple a day keeps the doctor away.",
        "Beauty is in the eye of the beholder.",
        "Better late than never.",
        "Blood is thicker than water.",
        "Curiosity killed the cat.",
        "Don't judge a book by its cover.",
        "Early to bed and early to rise makes a man healthy, wealthy, and wise.",
        "Easy come, easy go.",
        "Everything happens for a reason.",
        "Failure is not an option.",
        "Fortune favors the bold.",
        "Friends are like stars, you don't always see them, but they're always there.",
        "Good things come to those who wait.",
        "Happiness is the best medicine.",
        "He who hesitates is lost.",
        "Home is where the heart is.",
        "Honesty is the best policy.",
        "Hope for the best, but prepare for the worst.",
        "If at first you don't succeed, try, try again.",
        "If you can dream it, you can do it.",
        "Ignorance is bliss.",
        "It's always darkest before the dawn.",
        "It's not over till it's over.",
        "Jack of all trades, master of none.",
        "Knowledge is power.",
        "Laughter is the best medicine.",
        "Life is a journey, not a destination.",
        "Life is too short to be anything but happy.",
        "Love is blind.",
        "Love conquers all.",
        "Money can't buy happiness.",
        "Never give up on your dreams.",
        "Never judge a person by their appearance.",
        "No pain, no gain.",
        "Nothing ventured, nothing gained.",
        "One day at a time.",
        "Opportunity knocks but once.",
        "Patience is a virtue.",
        "Practice makes perfect.",
        "Pride comes before a fall.",
        "Procrastination is the thief of time.",
        "Rome wasn't built in a day.",
        "Seeing is believing.",
        "Slow and steady wins the race.",
        "Speech is silver, silence is gold.",
        "The best things in life are free.",
        "The early bird gets the worm.",
        "The future is in your hands.",
        "The grass is always greener on the other side.",
        "The greatest glory is not in never falling, but in rising every time we fall.",
        "The journey of a thousand miles begins with a single step.",
        "The only constant is change.",
        "There is no place like home.",
        "There's no such thing as a free lunch.",
        "Time flies when you're having fun.",
        "Too many cooks spoil the broth.",
        "Truth is stranger than fiction.",
        "Two heads are better than one.",
        "United we stand, divided we fall.",
        "Variety is the spice of life.",
        "What goes around, comes around.",
        "Where there's a will, there's a way.",
        "Winners never quit and quitters never win.",
        "Youth is wasted on the young."
    };

    // Get a random fortune
    int index = rand() % (sizeof(fortunes) / sizeof(char *));
    char *fortune = fortunes[index];

    // Print the fortune
    printf("Your fortune is: %s\n", fortune);

    return 0;
}