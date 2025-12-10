// gcc mandelbrot_music_main.c -lX11 -lm -o mandelbrot_music

//Need to prevent main() from being defined twice
#define main mandelbrot_main
#include "mandelbrot_audio.c"
#undef main

int main(void) {
    // Run the modified main function
    main_audio();
    return 0;
}
