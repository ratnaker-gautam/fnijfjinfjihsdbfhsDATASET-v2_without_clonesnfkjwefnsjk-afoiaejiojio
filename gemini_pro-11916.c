//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of fortunes
    char *fortunes[] = {
        "A beautiful, smart, and loving person will be coming into your life.",
        "A dubious friend may be an enemy in camouflage.",
        "A faithful friend is a strong defense.",
        "A fresh start will put you on your way to greater happiness.",
        "A golden egg of opportunity falls into your lap this month.",
        "A good friendship is like a sturdy ship: it can withstand choppy waters and still reach its destination.",
        "A journey of a thousand miles begins with a single step.",
        "A kind word is like a ray of sunshine in the darkness.",
        "A life spent making mistakes is not only more honorable, but more useful than a life spent doing nothing.",
        "A man is not old until regrets take the place of dreams.",
        "A new perspective will come with the new year.",
        "A smooth sea never made a skilled sailor.",
        "A stitch in time saves nine.",
        "A thousand-mile journey begins with a single step.",
        "A wise man learns by the mistakes of others, a fool by his own.",
        "All good things come to an end.",
        "All that glitters is not gold.",
        "All the world's a stage, and all the men and women merely players.",
        "Always remember that you are braver than you believe, stronger than you seem, and smarter than you think.",
        "An apple a day keeps the doctor away.",
        "Better safe than sorry.",
        "Do not let the behavior of others destroy your inner peace.",
        "Do unto others as you would have them do unto you.",
        "Don't be afraid to follow your dreams.",
        "Don't be afraid to make mistakes.",
        "Don't judge a book by its cover.",
        "Everything happens for a reason.",
        "Follow your heart.",
        "Fortune favors the bold.",
        "Good things come to those who wait.",
        "Happiness is a journey, not a destination.",
        "He who hesitates is lost.",
        "Home is where the heart is.",
        "Hope for the best, but prepare for the worst.",
        "Ignorance is bliss.",
        "It is better to give than to receive.",
        "It is never too late to be what you might have been.",
        "It takes a village to raise a child.",
        "Keep your friends close, but your enemies closer.",
        "Life is a gift.",
        "Life is short, so live each day to the fullest.",
        "Love is blind.",
        "Love is patient, love is kind.",
        "Money can't buy happiness.",
        "Never give up on your dreams.",
        "No pain, no gain.",
        "Patience is a virtue.",
        "Practice makes perfect.",
        "Slow and steady wins the race.",
        "The early bird gets the worm.",
        "The future is uncertain, but the present is yours.",
        "The greatest glory in living lies not in never falling, but in rising every time we fall.",
        "The journey is more important than the destination.",
        "The only person you are destined to become is the person you decide to be.",
        "The pen is mightier than the sword.",
        "The sun will rise again tomorrow.",
        "There is no place like home.",
        "There is no such thing as a free lunch.",
        "Time flies when you're having fun.",
        "To err is human; to forgive, divine.",
        "Too many cooks spoil the broth.",
        "Truth is stranger than fiction.",
        "Two heads are better than one.",
        "Virtue is its own reward.",
        "What goes around, comes around.",
        "When in doubt, do nothing.",
        "You can't have your cake and eat it too.",
        "You can't judge a book by its cover.",
        "You only live once, so make the most of it.",
        "Your attitude determines your altitude.",
    };

    // Get a random fortune
    int index = rand() % (sizeof(fortunes) / sizeof(char *));
    char *fortune = fortunes[index];

    // Print the fortune
    printf("%s\n", fortune);

    return 0;
}