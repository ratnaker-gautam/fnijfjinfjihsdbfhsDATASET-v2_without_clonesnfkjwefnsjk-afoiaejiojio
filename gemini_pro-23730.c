//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Array of fortunes
char *fortunes[] = {
    "A beautiful, intelligent, and loving person will soon enter your life.",
    "A dubious friend may be an enemy in disguise.",
    "A faithful friend is a precious jewel.",
    "A journey is coming, and it will change your life.",
    "A new love will come into your life soon.",
    "A stranger will soon enter your life and bring you great joy.",
    "All your hard work will soon pay off.",
    "Be careful of what you wish for, it may come true.",
    "Do not be afraid to take risks, they will pay off.",
    "Do not give up on your dreams, they will come true.",
    "Do not let fear hold you back, face it head on.",
    "Do not let others tell you what you can and cannot do.",
    "Do not worry about the future, it will take care of itself.",
    "Follow your heart, it will lead you to the right path.",
    "Great opportunities are coming your way, be ready to seize them.",
    "Happiness is around the corner, keep your eyes open.",
    "If you believe in yourself, anything is possible.",
    "It is never too late to follow your dreams.",
    "Keep your friends close, they will always be there for you.",
    "Life is a gift, cherish every moment.",
    "Listen to your intuition, it will guide you.",
    "Love is all around you, open your heart to it.",
    "Never give up on your dreams, they will come true.",
    "Only you can make your dreams come true.",
    "The future is bright, embrace it.",
    "The greatest glory in living lies not in never falling, but in rising every time we fall.",
    "The journey is the reward.",
    "The only limits are the ones you set.",
    "The time is now, do not wait for tomorrow.",
    "There is always hope, even in the darkest of times.",
    "There is no such thing as failure, only learning experiences.",
    "To succeed, you must first believe that you can.",
    "Trust your gut, it will lead you in the right direction.",
    "You are capable of anything you set your mind to.",
    "You are loved, never forget that.",
    "You are stronger than you think.",
    "You are unique, there is no one else like you.",
    "You have the power to make your dreams come true.",
    "You will find happiness if you look for it.",
    "Your future is bright, embrace it.",
    "Your past does not define you, your future does.",
    "Your thoughts create your reality.",
    "You are the architect of your own fate.",
    "You are capable of anything you set your mind to.",
    "Believe in yourself and you will achieve anything.",
    "The only limits are the ones you set for yourself.",
    "You are destined for greatness, never forget that.",
    "Your dreams will come true if you believe in them.",
    "You are capable of anything you set your mind to.",
    "You are unique and special, never forget that."
};

// Get a random fortune
char *get_fortune() {
    srand(time(NULL));
    int index = rand() % (sizeof(fortunes) / sizeof(fortunes[0]));
    return fortunes[index];
}

// Print a fortune
void print_fortune(char *fortune) {
    printf("Your fortune is: %s\n", fortune);
}

// Main function
int main() {
    char *fortune = get_fortune();
    print_fortune(fortune);
    return 0;
}