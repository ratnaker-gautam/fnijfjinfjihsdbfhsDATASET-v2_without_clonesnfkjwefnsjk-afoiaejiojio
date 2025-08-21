//Gemma-7B DATASET v1.0 Category: Digital signal processing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFERSIZE 1024

typedef struct {
    short samples[ BUFFERSIZE ];
    int write_ptr;
    int read_ptr;
} Buffer;

Buffer buffer;

void initialize_buffer( Buffer *buffer ) {
    buffer->write_ptr = 0;
    buffer->read_ptr = 0;
}

void enqueue( Buffer *buffer, short sample ) {
    buffer->samples[ buffer->write_ptr++ ] = sample;
    if ( buffer->write_ptr == buffer->read_ptr ) {
        buffer->write_ptr = 0;
    }
}

short dequeue( Buffer *buffer ) {
    short sample = buffer->samples[ buffer->read_ptr++ ];
    if ( buffer->read_ptr == buffer->write_ptr ) {
        buffer->read_ptr = 0;
    }
    return sample;
}

int main() {
    initialize_buffer( &buffer );

    // Generate a tone
    short tone_frequency = 440;
    short tone_duration = 1000;
    for ( int i = 0; i < tone_duration; i++ ) {
        short sample = sin( 2 * M_PI * tone_frequency * i / SAMPLE_RATE ) * 1000;
        enqueue( &buffer, sample );
    }

    // Play the tone
    for ( int i = 0; i < tone_duration; i++ ) {
        short sample = dequeue( &buffer );
        printf( "%hi ", sample );
    }

    return 0;
}