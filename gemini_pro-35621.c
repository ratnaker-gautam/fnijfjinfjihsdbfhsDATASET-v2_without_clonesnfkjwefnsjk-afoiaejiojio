//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the possible fortunes
const char *fortunes[] = {
    "A beautiful, smart, and loving person will soon enter your life.",
    "A dubious friend may be an enemy in disguise.",
    "A faithful friend is a precious gift.",
    "A journey of a thousand miles begins with a single step.",
    "A kind word is like a warm blanket on a cold day.",
    "A laugh is the best medicine.",
    "A little knowledge is a dangerous thing.",
    "All good things must come to an end.",
    "All the world's a stage, and we are merely players.",
    "An apple a day keeps the doctor away.",
    "Beauty is in the eye of the beholder.",
    "Better late than never.",
    "Curiosity killed the cat.",
    "Do unto others as you would have them do unto you.",
    "Don't bite the hand that feeds you.",
    "Don't count your chickens before they hatch.",
    "Don't judge a book by its cover.",
    "Early to bed and early to rise, makes a man healthy, wealthy, and wise.",
    "Every cloud has a silver lining.",
    "Every dog has its day.",
    "Failure is the mother of success.",
    "Follow your dreams.",
    "Fortune favors the bold.",
    "God helps those who help themselves.",
    "Great minds think alike.",
    "Half a loaf is better than none.",
    "Happiness is the best medicine.",
    "He who hesitates is lost.",
    "Honesty is the best policy.",
    "Hope for the best, but prepare for the worst.",
    "If at first you don't succeed, try, try again.",
    "If life gives you lemons, make lemonade.",
    "If the shoe fits, wear it.",
    "If you can't beat 'em, join 'em.",
    "If you don't stand for something, you'll fall for anything.",
    "If you want something done right, do it yourself.",
    "Ignorance is bliss.",
    "In God we trust.",
    "It is better to give than to receive.",
    "It is never too late to learn.",
    "It's all in the wrist.",
    "It's not the size of the dog in the fight, it's the size of the fight in the dog.",
    "It's what's on the inside that counts.",
    "Jack of all trades, master of none.",
    "Knowledge is power.",
    "Laughter is the best medicine.",
    "Life is a banquet, and most poor suckers are starving to death!",
    "Life is a journey, not a destination.",
    "Life is short, so eat dessert first.",
    "Life is what happens when you're making other plans.",
    "Love all, trust a few, do wrong to none.",
    "Love is blind.",
    "Love is the answer.",
    "Make hay while the sun shines.",
    "Man proposes, God disposes.",
    "Many hands make light work.",
    "Measure twice, cut once.",
    "Money can't buy happiness.",
    "More haste, less speed.",
    "Never give up on your dreams.",
    "Never put off until tomorrow what you can do today.",
    "No man is an island.",
    "Nothing is impossible.",
    "Nothing ventured, nothing gained.",
    "Once bitten, twice shy.",
    "One good turn deserves another.",
    "Only fools rush in.",
    "Opportunity knocks but once.",
    "Patience is a virtue.",
    "Practice makes perfect.",
    "Pride goes before a fall.",
    "Procrastination is the thief of time.",
    "Put your best foot forward.",
    "Quality is better than quantity.",
    "Quitters never win, and winners never quit.",
    "Rome wasn't built in a day.",
    "Seeing is believing.",
    "Slow and steady wins the race.",
    "Speech is silver, but silence is golden.",
    "Strike while the iron is hot.",
    "Take care of the pennies, and the dollars will take care of themselves.",
    "The best things in life are free.",
    "The early bird gets the worm.",
    "The future belongs to those who believe in the beauty of their dreams.",
    "The grass is always greener on the other side.",
    "The greatest glory in living lies not in never falling, but in rising every time we fall.",
    "The journey of a thousand miles begins with a single step.",
    "The only thing we have to fear is fear itself.",
    "The pen is mightier than the sword.",
    "The price of success is hard work, dedication to the job at hand, and the determination that whether we win or lose, we have applied the best of ourselves to the task at hand.",
    "The shortest distance between two points is a straight line.",
    "The squeaky wheel gets the oil.",
    "The truth will set you free.",
    "There is no place like home.",
    "There is no such thing as a free lunch.",
    "Time flies when you're having fun.",
    "Time heals all wounds.",
    "To err is human, to forgive divine.",
    "Too many cooks spoil the broth.",
    "Truth is stranger than fiction.",
    "Two heads are better than one.",
    "United we stand, divided we fall.",
    "Virtue is its own reward.",
    "Water seeks its own level.",
    "We are all in this together.",
    "We are what we repeatedly do. Excellence, then, is not an act, but a habit.",
    "Well begun is half done.",
    "What goes around comes around.",
    "When the going gets tough, the tough get going.",
    "When in doubt, do nothing.",
    "Where there's a will, there's a way.",
    "Winners never quit, and quitters never win.",
    "With great power comes great responsibility.",
    "You can't always get what you want.",
    "You can't judge a book by its cover.",
    "You can't win 'em all.",
    "You must kiss a lot of frogs before you find your prince."
};

// Define the number of fortunes
const int num_fortunes = sizeof(fortunes) / sizeof(fortunes[0]);

// Get a random fortune
char *get_fortune() {
    // Seed the random number generator
    srand(time(NULL));

    // Get a random number between 0 and the number of fortunes
    int index = rand() % num_fortunes;

    // Return the fortune at the given index
    return fortunes[index];
}

// Print a fortune
void print_fortune(char *fortune) {
    printf("%s\n", fortune);
}

// Get a fortune recursively
char *get_fortune_recursive(int depth) {
    // If the depth is 0, return a random fortune
    if (depth == 0) {
        return get_fortune();
    }

    // Otherwise, get a random fortune and print it
    char *fortune = get_fortune();
    printf("%s\n", fortune);

    // Recursively get another fortune
    return get_fortune_recursive(depth - 1);
}

// Main function
int main() {
    // Get a fortune recursively with a depth of 5
    char *fortune = get_fortune_recursive(5);

    // Print the fortune
    print_fortune(fortune);

    return 0;
}