#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define SAMPLE_RATE 44100
#define DURATION 10.0  // seconds
#define CHANNELS 1     // mono

// WAV file header structure
typedef struct {
    char riff[4];
    uint32_t fileSize;
    char wave[4];
    char fmt[4];
    uint32_t fmtSize;
    uint16_t format;
    uint16_t channels;
    uint32_t sampleRate;
    uint32_t byteRate;
    uint16_t blockAlign;
    uint16_t bitsPerSample;
    char data[4];
    uint32_t dataSize;
} WAVHeader;

// Musical notes in C major pentatonic scale (in Hz)
// This scale sounds pleasant and avoids dissonance
const double pentatonic[] = {
    261.63, // C4
    293.66, // D4
    329.63, // E4
    392.00, // G4
    440.00, // A4
    523.25, // C5
    587.33, // D5
    659.25, // E5
    783.99, // G5
    880.00  // A5
};
const int numNotes = 10;

// Write WAV header
void writeWAVHeader(FILE *file, uint32_t dataSize) {
    WAVHeader header = {
        .riff = {'R', 'I', 'F', 'F'},
        .fileSize = dataSize + 36,
        .wave = {'W', 'A', 'V', 'E'},
        .fmt = {'f', 'm', 't', ' '},
        .fmtSize = 16,
        .format = 1,  // PCM
        .channels = CHANNELS,
        .sampleRate = SAMPLE_RATE,
        .byteRate = SAMPLE_RATE * CHANNELS * 2,
        .blockAlign = CHANNELS * 2,
        .bitsPerSample = 16,
        .data = {'d', 'a', 't', 'a'},
        .dataSize = dataSize
    };
    fwrite(&header, sizeof(header), 1, file);
}

// Map pixel value (0-255) to a musical note
double pixelToNote(unsigned char pixel) {
    int noteIndex = (pixel * numNotes) / 256;
    if (noteIndex >= numNotes) noteIndex = numNotes - 1;
    return pentatonic[noteIndex];
}

// Smooth interpolation between frequencies
double smoothFrequencyTransition(double freq1, double freq2, double t) {
    // Use cosine interpolation for smoother transitions
    double factor = (1.0 - cos(t * M_PI)) / 2.0;
    return freq1 * (1.0 - factor) + freq2 * factor;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_image.png> <output.wav>\n", argv[0]);
        return 1;
    }

    // Load image
    int width, height, channels;
    unsigned char *image = stbi_load(argv[1], &width, &height, &channels, 0);
    if (!image) {
        printf("Failed to load image: %s\n", argv[1]);
        return 1;
    }
    printf("Loaded image: %dx%d with %d channels\n", width, height, channels);
    
    // Calculate total pixels
    long long totalPixels = (long long)width * height;
    printf("Total pixels: %lld\n", totalPixels);

    // Open output WAV file
    FILE *wavFile = fopen(argv[2], "wb");
    if (!wavFile) {
        printf("Failed to create WAV file: %s\n", argv[2]);
        stbi_image_free(image);
        return 1;
    }

    // Calculate total samples
    int totalSamples = (int)(SAMPLE_RATE * DURATION);
    uint32_t dataSize = totalSamples * sizeof(int16_t);
    printf("Total audio samples: %d\n", totalSamples);
    
    // Write WAV header
    writeWAVHeader(wavFile, dataSize);

    // Allocate audio buffer
    int16_t *audioBuffer = (int16_t*)calloc(totalSamples, sizeof(int16_t));
    if (!audioBuffer) {
        printf("Failed to allocate audio buffer\n");
        fclose(wavFile);
        stbi_image_free(image);
        return 1;
    }

    // Generate audio from pixels
    printf("Generating melodic audio...\n");
    
    // CHANGE 1: Slower scan rate for more melodic output
    // Each pixel will play for multiple samples (like a note duration)
    int samplesPerPixel = 100; // About 2.3ms per pixel
    int pixelsToScan = totalSamples / samplesPerPixel;
    
    double previousFreq = 261.63; // Start with C4
    
    for (int pixelNum = 0; pixelNum < pixelsToScan; pixelNum++) {
        if (pixelNum % 1000 == 0) {
            printf("Progress: %d%%\n", (int)((pixelNum * 100) / pixelsToScan));
        }
        
        // Map to actual pixel in image
        double pixelRatio = (double)pixelNum / (double)pixelsToScan;
        long long pixelIndex = (long long)(pixelRatio * totalPixels);
        
        if (pixelIndex >= totalPixels) {
            pixelIndex = totalPixels - 1;
        }
        
        int x = pixelIndex % width;
        int y = pixelIndex / width;
        
        long long idx = ((long long)y * width + x) * channels;
        
        if (idx >= 0 && idx < totalPixels * channels) {
            // Get RGB values
            unsigned char r = image[idx];
            unsigned char g = (channels > 1 && idx + 1 < totalPixels * channels) ? image[idx + 1] : r;
            unsigned char b = (channels > 2 && idx + 2 < totalPixels * channels) ? image[idx + 2] : r;
            
            // CHANGE 2: Use brightness to control volume, color to control pitch
            unsigned char brightness = (r + g + b) / 3;
            double volume = brightness / 255.0;
            
            // CHANGE 3: Map dominant color channel to note
            double targetFreq;
            if (r > g && r > b) {
                targetFreq = pixelToNote(r); // Red uses lower octave
            } else if (g > b) {
                targetFreq = pixelToNote(g) * 2.0; // Green uses middle octave
            } else {
                targetFreq = pixelToNote(b) * 4.0; // Blue uses higher octave
            }
            
            // Generate samples for this pixel
            for (int s = 0; s < samplesPerPixel; s++) {
                int sampleIndex = pixelNum * samplesPerPixel + s;
                if (sampleIndex >= totalSamples) break;
                
                double t = (double)sampleIndex / SAMPLE_RATE;
                double localT = (double)s / samplesPerPixel;
                
                // CHANGE 4: Smooth frequency transitions between pixels
                double currentFreq = smoothFrequencyTransition(previousFreq, targetFreq, localT);
                
                // CHANGE 5: Use multiple harmonics for richer sound
                double fundamental = sin(2.0 * M_PI * currentFreq * t);
                double harmonic2 = 0.3 * sin(2.0 * M_PI * currentFreq * 2.0 * t);
                double harmonic3 = 0.1 * sin(2.0 * M_PI * currentFreq * 3.0 * t);
                
                double amplitude = (fundamental + harmonic2 + harmonic3) * volume * 0.3;
                
                // CHANGE 6: Apply ADSR-like envelope for each "note"
                double envelope = 1.0;
                if (localT < 0.1) {
                    envelope = localT / 0.1; // Attack
                } else if (localT > 0.8) {
                    envelope = (1.0 - localT) / 0.2; // Release
                }
                amplitude *= envelope;
                
                audioBuffer[sampleIndex] = (int16_t)(amplitude * 32767.0);
            }
            
            previousFreq = targetFreq;
        }
    }

    // CHANGE 7: Add subtle reverb effect
    printf("Adding reverb...\n");
    int reverbDelay = SAMPLE_RATE / 10; // 100ms delay
    double reverbDecay = 0.3;
    
    for (int i = reverbDelay; i < totalSamples; i++) {
        int16_t delayed = audioBuffer[i - reverbDelay];
        int32_t mixed = audioBuffer[i] + (int16_t)(delayed * reverbDecay);
        
        // Clamp
        if (mixed > 32767) mixed = 32767;
        if (mixed < -32768) mixed = -32768;
        audioBuffer[i] = (int16_t)mixed;
    }

    // Write audio data
    fwrite(audioBuffer, sizeof(int16_t), totalSamples, wavFile);
    
    // Cleanup
    free(audioBuffer);
    fclose(wavFile);
    stbi_image_free(image);
    
    printf("Successfully created melodic %s\n", argv[2]);
    return 0;
}
