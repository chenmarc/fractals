#include "FPToolkit.c"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <complex.h>

//Mandelbrot variables
double x = 0.0;
double y = 0.0;
const int swidth = 800;
const int sheight = 800;
complex double z, c;
double a = 0.0;
double b = 0.0;
double ORIGIN[2] = {0.0, 0.0};
double radius = 2.0;

//RGB arrays
double * red_values = NULL;
double * green_values = NULL;
double * blue_values = NULL;
int rgb_index = 0;

/* C Pentatonic scale frequencies in Hz
const double pentatonic_freqs[] = {261.63, 293.66, 329.63, 392.00, 440.00, 523.25};
const int num_notes = 6; */

//C and F# major pentatonic scale frequencies (Hz): C4, D4, E4, G4, A4, C5
// F#4, G#4, A#4, C#5, D#5, F#5
const double pentatonic_freqs[] = {
    261.63, 293.66, 329.63, 392.00, 440.00, 523.25,  //C major freqs
    369.99, 415.30, 466.16, 554.37, 622.25, 739.99   //F# major freqs
};
const int num_notes = 12; //2 Cs and 2 F#s

// WAV file structures
typedef struct {
    char riff[4];
    uint32_t file_size;
    char wave[4];
} wav_header_t;

typedef struct {
    char fmt[4];
    uint32_t chunk_size;
    uint16_t format;
    uint16_t channels;
    uint32_t sample_rate;
    uint32_t byte_rate;
    uint16_t block_align;
    uint16_t bits_per_sample;
} fmt_chunk_t;

typedef struct {
    char data[4];
    uint32_t data_size;
} data_chunk_t;

//Store RGB values
void store_rgb(double r, double g, double b) 
{
    if (rgb_index < swidth * sheight) 
    {
        red_values[rgb_index] = r;
        green_values[rgb_index] = g;
        blue_values[rgb_index] = b;
        ++rgb_index;
    }
}

//Set gradient colors
void set_gradient_color(int iteration, int max_iterations) 
{
    
    double r, g, b;
    if (iteration == max_iterations) 
    {
        r = 0.0; g = 0.0; b = 0.0; //black
    } else 
    {
        double t = (double)iteration / (double)max_iterations;
        r = 9.0 * (1.0 - t) * t * t * t;
        g = 15.0 * (1.0 - t) * (1.0 - t) * t * t;
        b = 8.5 * (1.0 - t) * (1.0 - t) * (1.0 - t) * t;
        
        r = r + 0.5 * sin(t * 3.14159 * 4.0) * (1.0 - t);
        g = g + 0.3 * sin(t * 3.14159 * 6.0) * (1.0 - t);
        b = b + 0.7;
        //clamping to between 0 and 1
        r = fmax(0.0, fmin(1.0, r));
        g = fmax(0.0, fmin(1.0, g));
        b = fmax(0.0, fmin(1.0, b));
    }
    
    G_rgb(r, g, b);
    store_rgb(r, g, b);
}

//Generate mandelbrot
void mandle() 
{
    rgb_index = 0;
    for (int px = 0; px < swidth; ++px) 
    {
        for (int py = 0; py < sheight; ++py) 
        {
            a = -2 + (4.0 * px) / swidth;
            b = -2 + (4.0 * py) / sheight;
            c = a + b * I;
            z = 0.0;
            int k;
            for (k = 0; k < 200; ++k) 
            {
                z = (z * z) + c;
                if (cabs(z) >= 2.0)
                {
                    break;
                }
            }
            set_gradient_color(k, 200);
            G_point(px, py);
        }
    }
}

//Map RGB valus to a note index
int rgb_to_note_index(double r, double g, double b) 
{
    double luminance = 0.299 * r + 0.587 * g + 0.114 * b;
    int index = (int)(luminance * (num_notes - 1) + 0.5);
    if (index < 0) index = 0;
    if (index >= num_notes) index = num_notes - 1;
    return index;
}

// Generate sine wave
void generate_sine_wave(int16_t *buffer, int num_samples, double frequency, int sample_rate) {
    double amplitude = 16000.0;
    for (int i = 0; i < num_samples; i++) {
        double t = (double)i / sample_rate;
        buffer[i] = (int16_t)(amplitude * sin(2.0 * M_PI * frequency * t));
    }
}

// Create WAV file
void create_wav_from_rgb(const char *filename) {
    int sample_rate = 44100;
    double note_duration = 0.25;
    int samples_per_note = (int)(sample_rate * note_duration);
    
    int step = 100;
    int num_pixels = swidth * sheight;
    int num_notes_to_play = num_pixels / step;
    if (num_notes_to_play > 1000) num_notes_to_play = 1000;
    
    int total_samples = num_notes_to_play * samples_per_note;
    
    int16_t *audio_buffer = (int16_t*)malloc(total_samples * sizeof(int16_t));
    if (!audio_buffer) {
        printf("Memory allocation failed\n");
        return;
    }
    
    printf("Generating audio...\n");
    for (int i = 0; i < num_notes_to_play; i++) {
        int pixel_index = i * step;
        double r = red_values[pixel_index];
        double g = green_values[pixel_index];
        double b = blue_values[pixel_index];
        
        int note_index = rgb_to_note_index(r, g, b);
        double frequency = pentatonic_freqs[note_index];
        
        generate_sine_wave(&audio_buffer[i * samples_per_note], samples_per_note, frequency, sample_rate);
    }
    
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        printf("Cannot open file %s\n", filename);
        free(audio_buffer);
        return;
    }
    
    wav_header_t wav_header = {
        .riff = {'R', 'I', 'F', 'F'},
        .file_size = 36 + total_samples * 2,
        .wave = {'W', 'A', 'V', 'E'}
    };
    
    fmt_chunk_t fmt_chunk = {
        .fmt = {'f', 'm', 't', ' '},
        .chunk_size = 16,
        .format = 1,
        .channels = 1,
        .sample_rate = sample_rate,
        .byte_rate = sample_rate * 2,
        .block_align = 2,
        .bits_per_sample = 16
    };
    
    data_chunk_t data_chunk = {
        .data = {'d', 'a', 't', 'a'},
        .data_size = total_samples * 2
    };
    
    fwrite(&wav_header, sizeof(wav_header_t), 1, fp);
    fwrite(&fmt_chunk, sizeof(fmt_chunk_t), 1, fp);
    fwrite(&data_chunk, sizeof(data_chunk_t), 1, fp);
    fwrite(audio_buffer, sizeof(int16_t), total_samples, fp);
    
    fclose(fp);
    free(audio_buffer);
    
    printf("WAV file created: %s\n", filename);
    printf("Duration: %.2f seconds\n", (double)total_samples / sample_rate);
    printf("Notes played: %d\n", num_notes_to_play);
}

int main(void) {
    // Allocate RGB arrays
    red_values = (double*)malloc(swidth * sheight * sizeof(double));
    green_values = (double*)malloc(swidth * sheight * sizeof(double));
    blue_values = (double*)malloc(swidth * sheight * sizeof(double));
    
    if (!red_values || !green_values || !blue_values) {
        printf("Memory allocation failed\n");
        return 1;
    }
    
    // Initialize graphics
    G_init_graphics(swidth, sheight);
    G_rgb(1.0, 1.0, 1.0);
    G_clear();
    
    printf("Generating Mandelbrot set...\n");
    mandle();
    
    printf("Creating audio file...\n");
    create_wav_from_rgb("mandelbrot_music.wav");
    
    printf("Press any key to exit...\n");
    G_wait_key();
    
    // Cleanup
    free(red_values);
    free(green_values);
    free(blue_values);
    
    return 0;
}
