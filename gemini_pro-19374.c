//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Initialize the game state
int ball_x = WIDTH / 2;
int ball_y = HEIGHT / 2;
int ball_dx = 1;
int ball_dy = -1;
int paddle1_y = HEIGHT / 2 - 3;
int paddle2_y = HEIGHT / 2 - 3;
int score1 = 0;
int score2 = 0;

// Draw the game state
void draw() {
  // Clear the screen
  printf("\n");

  // Draw the top border
  for (int i = 0; i < WIDTH; i++) {
    printf("-");
  }
  printf("\n");

  // Draw the game area
  for (int i = 0; i < HEIGHT; i++) {

    // Draw the left border
    printf("|");

    // Draw the ball
    if (i == ball_y && ball_x == 0) {
      printf("O");
    } else {
      printf(" ");
    }

    // Draw the paddles
    if (i >= paddle1_y && i < paddle1_y + 6 && ball_x == 1) {
      printf("|");
    } else if (i >= paddle2_y && i < paddle2_y + 6 && ball_x == WIDTH-1) {
      printf("|");
    } else {
      printf(" ");
    }

    // Draw the right border
    printf("|");

    // Newline
    printf("\n");
  }

  // Draw the bottom border
  for (int i = 0; i < WIDTH; i++) {
    printf("-");
  }
  printf("\n");

  // Display the scores
  printf("Score 1: %d\n", score1);
  printf("Score 2: %d\n", score2);
}


int x;
int y;
int a=0;
// Update the game state
void update() {
  // Update the ball's position
  ball_x += ball_dx;
  ball_y += ball_dy;
  // Check if the ball hit the top or bottom wall
  if (ball_y == 0 || ball_y == HEIGHT - 1) {
    ball_dy *= -1;
  }

  // Check if the ball hit the left or right wall
  if (ball_x == 0) {
    score2++;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dx = 1;
    ball_dy = -1;
  } else if (ball_x == WIDTH - 1) {
    score1++;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dx = -1;
    ball_dy = -1;
  }

  // Check if the ball hit the paddles
  if (ball_x == 1 && ball_y >= paddle1_y && ball_y < paddle1_y + 6) {
    ball_dx *= -1;
  } else if (ball_x == WIDTH - 2 && ball_y >= paddle2_y && ball_y < paddle2_y + 6) {
    ball_dx *= -1;
  }
  
    if(ball_y==HEIGHT/2-3 || ball_y==HEIGHT/2-2 || ball_y==HEIGHT/2-1){
	     a=1;
	     srand ( time(NULL) );
	     y= rand() % 4+1;
	    }
	
	else if(ball_y==HEIGHT/2+3 || ball_y==HEIGHT/2+2 || ball_y==HEIGHT/2+1){
	     a=1;
	     srand ( time(NULL) );
	     y= rand() % 4+5;
	     }
	 
	else if(ball_y==HEIGHT/2){
	      a=1;
	     srand ( time(NULL) );
	     y= rand() % 2+8;
	     }
	else{
	  a=0;
	}
	
	if(a==1){
	  
	  
  if(y==1 || y==4 || y==7)
      ball_dy=-1;
  else if(y==2 || y==5 || y==8)
      ball_dy=1;
  else if(y==3 || y==6){
      ball_dy=0;
      ball_dx=0;
  }
  
  a=0;
  
}

}

// Get the user input
void input() {
  // Get the user's input
  char c = getchar();
  // Move the paddles up or down
  if (c == 'w') {
    paddle1_y--;
  } else if (c == 's') {
    paddle1_y++;
  }
  if (c == 'o') {
    paddle2_y--;
  } else if (c == 'l') {
    paddle2_y++;
  }

  // Exit the game
  if (c == 'q') {
    exit(0);
  }
}

// Main game loop
int main() {
  // Initialize the game state
  srand(time(NULL));
  ball_x = WIDTH / 2;
  ball_y = HEIGHT / 2;
  ball_dx = 1;
  ball_dy = -1;
  paddle1_y = HEIGHT / 2 - 3;
  paddle2_y = HEIGHT / 2 - 3;
  score1 = 0;
  score2 = 0;

  // Main game loop
  while (1) {
    // Draw the game state
    draw();

    // Update the game state
    update();

    // Get the user input
    input();
  }

  return 0;
}