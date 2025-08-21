//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the fortunes
char *fortunes[] = {
  "A beautiful, smart, and loving person will be coming into your life.",
  "A dubious friend may be an enemy in camouflage.",
  "A faithful friend is a strong defense.",
  "A journey of a thousand miles begins with a single step.",
  "A kind word will keep someone warm for three winter months.",
  "All the darkness in the world cannot extinguish the light of a single candle.",
  "Believe you can and you're halfway there.",
  "Do not go where the path may lead, go instead where there is no path and leave a trail.",
  "Do not let the behavior of others destroy your inner peace.",
  "Do not let your difficulties fill you with anxiety; after all, it is only in the darkest nights that stars shine more brightly.",
  "Do not worry about tomorrow, for tomorrow will worry about itself. Each day has enough trouble of its own.",
  "Even the darkest night will end and the sun will rise.",
  "Failure is not the opposite of success; it's part of it.",
  "Follow your dreams, they know the way.",
  "Fortune favors the bold.",
  "Great minds discuss ideas; average minds discuss events; small minds discuss people.",
  "He who angers you conquers you.",
  "I am not afraid of an army of lions led by a sheep, but I am afraid of an army of sheep led by a lion.",
  "If you can't fly then run, if you can't run then walk, if you can't walk then crawl, but whatever you do you have to keep moving forward.",
  "If you want to be happy, be.",
  "In three words I can sum up everything I've learned about life: it goes on.",
  "It does not matter how slowly you go so long as you do not stop.",
  "It is better to light a candle than to curse the darkness.",
  "It is during our darkest moments that we must focus to see the light.",
  "It is not the mountain we conquer but ourselves.",
  "It's not whether you get knocked down, it's whether you get back up.",
  "Keep your face to the sunshine and you cannot see a shadow.",
  "Life is a journey, not a destination.",
  "Life is like a box of chocolates, you never know what you're gonna get.",
  "Life is short, break the rules, forgive quickly, kiss slowly, love truly, laugh uncontrollably, and never regret anything that made you smile.",
  "Many of life's failures are people who did not realize how close they were to success when they gave up.",
  "May you live all the days of your life.",
  "Never give up on a dream just because of the time it will take to accomplish it. The time will pass anyway.",
  "No act of kindness, no matter how small, is ever wasted.",
  "Only a life lived for others is a life worthwhile.",
  "Our greatest glory is not in never falling, but in rising every time we fall.",
  "Peace comes from within. Do not seek it without.",
  "Remember that the happiest people are not those getting more, but those giving more.",
  "The best and most beautiful things in the world cannot be seen or even touched - they must be felt with the heart.",
  "The greatest glory in living lies not in never falling, but in rising every time we fall.",
  "The only person you are destined to become is the person you decide to be.",
  "The only true wisdom is in knowing you know nothing.",
  "The world is a book and those who do not travel read only one page.",
  "The world is a dangerous place, not because of those who do evil, but because of those who look on and do nothing.",
  "The world needs dreamers and the world needs doers. But above all, the world needs dreamers who do.",
  "There is no greater agony than bearing an untold story inside you.",
  "There is nothing impossible to him who will try.",
  "Things do not happen. Things are made to happen.",
  "To be yourself in a world that is constantly trying to make you something else is the greatest accomplishment.",
  "Today is the first day of the rest of your life.",
  "We are all here for a reason. Find yours.",
  "When everything seems to be going against you, remember that the airplane takes off against the wind, not with it.",
  "Wherever you go, go with all your heart.",
  "You can't go back and change the beginning, but you can start where you are and change the ending.",
  "You do not find the happy life. You make it.",
  "Your time is limited, so don't waste it living someone else's life.",
  "You are never too old to set another goal or to dream a new dream."
};

// Get a random number between 0 and the number of fortunes
int get_random_number(int max) {
  srand(time(NULL));
  return rand() % max;
}

// Get a random fortune
char *get_random_fortune() {
  int random_number = get_random_number(sizeof(fortunes) / sizeof(char *));
  return fortunes[random_number];
}

// Print the fortune
void print_fortune(char *fortune) {
  printf("Your fortune is: %s\n", fortune);
}

// Main function
int main() {
  // Get a random fortune
  char *fortune = get_random_fortune();

  // Print the fortune
  print_fortune(fortune);

  return 0;
}