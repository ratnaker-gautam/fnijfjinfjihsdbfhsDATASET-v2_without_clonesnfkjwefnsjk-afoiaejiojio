//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
  int player1_score = 0;
  int player2_score = 0;

  char player1_message[MAX_BUFFER_SIZE];
  char player2_message[MAX_BUFFER_SIZE];

  // Initialize the game
  printf("Welcome to the sentiment analysis game!\n");
  printf("-------------------------\n");
  printf("Player 1, please enter your message: ");

  // Get player 1's message
  fgets(player1_message, MAX_BUFFER_SIZE, stdin);

  // Analyze player 1's message
  int sentiment1 = sentiment_analysis(player1_message);

  // Update player 1's score
  player1_score += sentiment1;

  // Display player 1's score
  printf("Player 1's score: %d\n", player1_score);

  // Get player 2's message
  printf("Player 2, please enter your message: ");
  fgets(player2_message, MAX_BUFFER_SIZE, stdin);

  // Analyze player 2's message
  int sentiment2 = sentiment_analysis(player2_message);

  // Update player 2's score
  player2_score += sentiment2;

  // Display player 2's score
  printf("Player 2's score: %d\n", player2_score);

  // Determine the winner
  if (player1_score > player2_score)
  {
    printf("Player 1 wins!\n");
  }
  else if (player2_score > player1_score)
  {
    printf("Player 2 wins!\n");
  }
  else
  {
    printf("It's a draw!\n");
  }

  return 0;
}

int sentiment_analysis(char *message)
{
  // Count the number of positive words in the message
  int num_positive_words = count_positive_words(message);

  // Count the number of negative words in the message
  int num_negative_words = count_negative_words(message);

  // Return the sentiment score
  return num_positive_words - num_negative_words;
}

int count_positive_words(char *message)
{
  // Create an array of positive words
  char *positive_words[] = {"happy", "joy", "love", "good", "excellent"};

  // Iterate over the message and count the number of positive words
  int num_positive_words = 0;
  for (int i = 0; i < 5; i++)
  {
    if (strstr(message, positive_words[i]) != NULL)
    {
      num_positive_words++;
    }
  }

  return num_positive_words;
}

int count_negative_words(char *message)
{
  // Create an array of negative words
  char *negative_words[] = {"sad", "angry", "hate", "bad", "terrible"};

  // Iterate over the message and count the number of negative words
  int num_negative_words = 0;
  for (int i = 0; i < 5; i++)
  {
    if (strstr(message, negative_words[i]) != NULL)
    {
      num_negative_words++;
    }
  }

  return num_negative_words;
}