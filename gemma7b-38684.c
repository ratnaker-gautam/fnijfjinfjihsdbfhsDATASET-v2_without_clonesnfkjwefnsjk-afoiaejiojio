//Gemma-7B DATASET v1.0 Category: Audio processing ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFERSIZE 1024

typedef struct AudioSample {
  short sample[ BUFFERSIZE ];
  int offset;
} AudioSample;

AudioSample sample_pool[ 10 ];

void create_samples( void ) {
  for( int i = 0; i < 10; i++ ) {
    sample_pool[ i ].offset = 0;
    sample_pool[ i ].sample[ 0 ] = 127;
    sample_pool[ i ].sample[ 1 ] = 0;
    sample_pool[ i ].sample[ 2 ] = -127;
  }
}

void play_samples( int sample_index ) {
  AudioSample sample = sample_pool[ sample_index ];

  for( int i = 0; i < BUFFERSIZE; i++ ) {
    int sample_value = sample.sample[ i ] + sample.offset;
    sample_value = limit_sample_value( sample_value );
    printf( "%d ", sample_value );
  }

  printf( "\n" );
}

int limit_sample_value( int value ) {
  if( value > 127 ) {
    return 127;
  } else if( value < -127 ) {
    return -127;
  } else {
    return value;
  }
}

int main( void ) {
  create_samples();
  play_samples( 0 );
  play_samples( 2 );

  return 0;
}