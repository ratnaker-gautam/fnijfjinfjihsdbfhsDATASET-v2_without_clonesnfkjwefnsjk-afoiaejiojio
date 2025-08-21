//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Array of possible fortunes
char *fortunes[] = {
  "A beautiful, smart, and loving person will be coming into your life.",
  "A dubious friend may be an enemy in camouflage.",
  "A faithful friend is a strong defense.",
  "A journey of a thousand miles begins with a single step.",
  "A kind word is like a spring day.",
  "A lifetime of happiness lies ahead for you.",
  "All the troubles you have will pass away soon.",
  "An acquaintance will soon become a good friend.",
  "Believe it can be done.",
  "Do not be discouraged. Keep on trying.",
  "Failure is the path to success.",
  "Good things take time.",
  "Happiness is the best medicine.",
  "Hard work will pay off in the end.",
  "If you believe in yourself, anything is possible.",
  "If you want something done right, do it yourself.",
  "It is better to give than to receive.",
  "It is never too late to be what you might have been.",
  "Just one small positive thought in the morning can change your whole day.",
  "Laughter is the best medicine.",
  "Life is a gift. Enjoy it while you have it.",
  "Life is too short to be anything but happy.",
  "Live each day to the fullest.",
  "Love is the most powerful force in the universe.",
  "Many of life's failures are people who did not realize how close they were to success when they gave up.",
  "Never give up on your dreams.",
  "No one is perfect. Forgive yourself and others.",
  "Opportunity knocks but once.",
  "The best is yet to come.",
  "The early bird gets the worm.",
  "The future belongs to those who believe in the beauty of their dreams.",
  "The greatest glory in living lies not in never falling, but in rising every time we fall.",
  "The only person you are destined to become is the person you decide to be.",
  "The only way to do great work is to love what you do.",
  "The pain you feel today will be the strength you feel tomorrow.",
  "The world is a book and those who do not travel read only one page.",
  "There is no substitute for hard work.",
  "There is nothing impossible to him who will try.",
  "Things may come to those who wait, but only the things left by those who hustle.",
  "Time is precious. Do not waste it.",
  "To succeed in life, you need three things: a wishbone, a backbone, and a funny bone.",
  "Vision without action is merely a dream.",
  "What you do today can improve all your tomorrows.",
  "When life gives you lemons, make lemonade.",
  "You can do anything you set your mind to.",
  "You are stronger than you think you are.",
  "You are the master of your own destiny.",
  "You are unique and special.",
  "Your future is bright.",
  "Your greatest success is just around the corner."
};

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Get a random fortune
  int index = rand() % (sizeof(fortunes) / sizeof(fortunes[0]));
  char *fortune = fortunes[index];

  // Print the fortune
  printf("%s\n", fortune);

  return 0;
}