//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const char *fortunes[] = {
    "A beautiful, smart, and loving person will be coming into your life.",
    "A faithful friend is a strong defense.",
    "A fresh start will put you on the path to success.",
    "A kind gesture can change someone's day.",
    "A little knowledge can go a long way.",
    "All good things come to those who wait.",
    "All the world's a stage, and we are merely players.",
    "An apple a day keeps the doctor away.",
    "Another day, another opportunity.",
    "As you sow, so shall you reap.",
    "Believe in yourself, and you can achieve anything.",
    "Better late than never.",
    "Change is the only constant.",
    "Curiosity is the key to knowledge.",
    "Do not judge a book by its cover.",
    "Do unto others as you would have them do unto you.",
    "Don't give up on your dreams.",
    "Early to bed and early to rise makes a man healthy, wealthy, and wise.",
    "Every cloud has a silver lining.",
    "Every day is a new beginning.",
    "Every dog has its day.",
    "Every man is the architect of his own fortune.",
    "Failure is not an option.",
    "Follow your heart.",
    "Fortune favors the bold.",
    "Good things come to those who wait.",
    "Happiness is a journey, not a destination.",
    "He who hesitates is lost.",
    "Honesty is the best policy.",
    "Hope for the best, but prepare for the worst.",
    "If at first you don't succeed, try, try again.",
    "If you can dream it, you can do it.",
    "If you fail to plan, you plan to fail.",
    "If you want something done right, do it yourself.",
    "Ignorance is bliss.",
    "In God we trust.",
    "It is better to give than to receive.",
    "It is never too late to learn.",
    "It is not the size of the dog in the fight, but the size of the fight in the dog.",
    "It takes a village to raise a child.",
    "Knowledge is power.",
    "Laughter is the best medicine.",
    "Life is a gift.",
    "Life is a journey, not a destination.",
    "Life is too short to be anything but happy.",
    "Love conquers all.",
    "Love is the greatest gift of all.",
    "Money can't buy happiness.",
    "Never give up on your dreams.",
    "Never say never.",
    "No man is an island.",
    "Nothing is impossible.",
    "One day at a time.",
    "Only the best is good enough.",
    "Opportunity knocks but once.",
    "Our greatest glory is not in never failing, but in rising every time we fall.",
    "Patience is a virtue.",
    "Practice makes perfect.",
    "Rome wasn't built in a day.",
    "Seize the day.",
    "Success is not final, failure is not fatal: it is the courage to continue that counts.",
    "The best is yet to come.",
    "The early bird gets the worm.",
    "The future is bright.",
    "The greatest glory in living lies not in never falling, but in rising every time we fall.",
    "The journey of a thousand miles begins with a single step.",
    "The only constant is change.",
    "The only limit is your imagination.",
    "The pen is mightier than the sword.",
    "The race is not always to the swift, but that's the way to bet.",
    "The truth will set you free.",
    "There is no place like home.",
    "There is no such thing as a free lunch.",
    "Time flies when you're having fun.",
    "To err is human; to forgive, divine.",
    "Tomorrow is another day.",
    "Two heads are better than one.",
    "Virtue is its own reward.",
    "We are all in this together.",
    "What goes around, comes around.",
    "When life gives you lemons, make lemonade.",
    "Where there's a will, there's a way.",
    "Winners never quit, and quitters never win.",
    "You can't have your cake and eat it too.",
    "You can't judge a book by its cover.",
    "You can't win them all.",
    "You miss 100% of the shots you don't take.",
    "You only live once.",
    "You reap what you sow.",
    "Your attitude determines your altitude."
};

int main() {
    // Seed the random number generator.
    srand(time(NULL));

    // Get a random fortune.
    int randomIndex = rand() % (sizeof(fortunes) / sizeof(fortunes[0]));
    const char *fortune = fortunes[randomIndex];

    // Print the fortune.
    printf("%s\n", fortune);

    return 0;
}