//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>

// Define the sample rate and number of channels
#define SAMPLE_RATE  (44100)
#define NUM_CHANNELS (2)

// Define the block size (number of samples per buffer)
#define BLOCK_SIZE  (1024)

// Define the number of seconds to record
#define SECONDS_TO_RECORD  (5)

// Create a portaudio stream
PaStream *stream;

// Create a buffer to store the recorded samples
float *buffer;

// Create a function to handle the audio callback
static int recordCallback( const void *inputBuffer, void *outputBuffer,
                            unsigned long framesPerBuffer,
                            const PaStreamCallbackTimeInfo* timeInfo,
                            PaStreamCallbackFlags statusFlags,
                            void *userData )
{
    // Cast the input buffer to a float array
    const float *inBuffer = (const float *)inputBuffer;

    // Cast the output buffer to a float array
    float *outBuffer = (float *)outputBuffer;

    // Loop through the samples in the buffer
    for ( int i = 0; i < framesPerBuffer; i++ )
    {
        // Read the left and right channel samples
        float left = inBuffer[2*i];
        float right = inBuffer[2*i+1];

        // Apply a simple delay effect
        float delayedLeft = left * 0.5;
        float delayedRight = right * 0.5;

        // Write the delayed samples to the output buffer
        outBuffer[2*i] = delayedLeft;
        outBuffer[2*i+1] = delayedRight;
    }

    // Return paContinue to keep the stream running
    return paContinue;
}

// Create a function to start recording
static int startRecording()
{
    // Initialize portaudio
    PaError err = Pa_Initialize();
    if ( err != paNoError )
    {
        fprintf( stderr, "Error initializing portaudio: %s\n", Pa_GetErrorText( err ) );
        return -1;
    }

    // Open a portaudio stream
    err = Pa_OpenDefaultStream( &stream, NUM_CHANNELS, NUM_CHANNELS, paFloat32, SAMPLE_RATE, BLOCK_SIZE, recordCallback, NULL );
    if ( err != paNoError )
    {
        fprintf( stderr, "Error opening portaudio stream: %s\n", Pa_GetErrorText( err ) );
        return -1;
    }

    // Start the stream
    err = Pa_StartStream( stream );
    if ( err != paNoError )
    {
        fprintf( stderr, "Error starting portaudio stream: %s\n", Pa_GetErrorText( err ) );
        return -1;
    }

    return 0;
}

// Create a function to stop recording
static void stopRecording()
{
    // Stop the stream
    Pa_StopStream( stream );

    // Close the stream
    Pa_CloseStream( stream );

    // Terminate portaudio
    Pa_Terminate();
}

int main(int argc, char *argv[])
{
    // Start recording
    int err = startRecording();
    if ( err != 0 )
    {
        return err;
    }

    // Record for a few seconds
    Pa_Sleep( SECONDS_TO_RECORD * 1000 );

    // Stop recording
    stopRecording();

    return 0;
}