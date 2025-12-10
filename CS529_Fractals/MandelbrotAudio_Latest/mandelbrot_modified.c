#include  "FPToolkit.c"
#include <stdio.h>
#include <math.h>
#include <complex.h>

double x= 0.0;
double y = 0.0;
const int swidth = 800 ;
const int sheight = 800 ;
complex double z, c;
double a = 0.0;
double b = 0.0;

double ORIGIN[2] = {0.0, 0.0};
double radius = 2.0;

// Arrays to store RGB values
double *red_values = NULL;
double *green_values = NULL;
double *blue_values = NULL;
int rgb_index = 0;

void mandle(void);
void mandle_zoom(double radius, double * depth);
double new_window_dim();
void set_gradient_color(int iteration, int max_iterations);
void store_rgb(double r, double g, double b);

int main(void)
{
    // Allocate memory for RGB arrays
    red_values = (double*)malloc(swidth * sheight * sizeof(double));
    green_values = (double*)malloc(swidth * sheight * sizeof(double));
    blue_values = (double*)malloc(swidth * sheight * sizeof(double));
    
    G_init_graphics(swidth,sheight) ; 
    G_rgb(1.0, 1.0, 1.0); // White
    G_clear();

    double depth;
    printf("Enter a depth for the number of zoom ins:");
    scanf("%le", &depth);
    
    mandle_zoom(radius, &depth);

    G_wait_key();
    
    // Clean up
    free(red_values);
    free(green_values);
    free(blue_values);

    return 0;
}

// Function to store RGB values
void store_rgb(double r, double g, double b)
{
    if (rgb_index < swidth * sheight) {
        red_values[rgb_index] = r;
        green_values[rgb_index] = g;
        blue_values[rgb_index] = b;
        rgb_index++;
    }
}

// Function to set gradient colors based on iteration count
void set_gradient_color(int iteration, int max_iterations)
{
    double r, g, b;
    
    if (iteration == max_iterations) {
        // Inside the set - black
        r = 0.0;
        g = 0.0;
        b = 0.0;
    } else {
        // Outside the set - create a gradient
        double t = (double)iteration / (double)max_iterations;
        
        // Create a nice blue to white gradient with some color variation
        r = 9.0 * (1.0 - t) * t * t * t;
        g = 15.0 * (1.0 - t) * (1.0 - t) * t * t;
        b = 8.5 * (1.0 - t) * (1.0 - t) * (1.0 - t) * t;
        
        // Add some color cycling for more interesting patterns
        r = r + 0.5 * sin(t * 3.14159 * 4.0) * (1.0 - t);
        g = g + 0.3 * sin(t * 3.14159 * 6.0) * (1.0 - t);
        b = b + 0.7;
        
        // Clamp values to [0, 1]
        r = fmax(0.0, fmin(1.0, r));
        g = fmax(0.0, fmin(1.0, g));
        b = fmax(0.0, fmin(1.0, b));
    }
    
    G_rgb(r, g, b);
    store_rgb(r, g, b);
}

//Takes new center point and new radius point
void mandle()
{
    rgb_index = 0; // Reset index
    for (double x =0.0; x < swidth; ++x)
    {
        for (double y = 0.0; y < sheight; ++y)
        {

            a = -2 + (4.0 * x) / swidth;
            b = -2 + (4.0 * y) / sheight;
            c = a + b * I;
            z = 0.0;
            G_rgb(0.0,0.0,0.0);

            for (int k = 0; k < 200; ++k)
            {
                z = ((z*z) + c);

                if (cabs(z) >= 2.0)
                {
                    set_gradient_color(k, 200);
                    break;
                }
            }
            
            G_point(x, y);
        }
    }
};

//Takes new center point and new radius point
void mandle_zoom(double radius, double * depth)
{
    if(*depth <= 0) return;

    rgb_index = 0; // Reset index for each zoom level
    int max_iterations = 200 + (int)(50 * (2.0 - radius)); // Increase iterations as we zoom in
    
    for (double x =0.0; x < swidth; ++x)
    {
        for (double y = 0.0; y < sheight; ++y)
        {

            a = ORIGIN[0] -radius + ((2.0 * radius) * x) / swidth;
            b = ORIGIN[1] -radius + ((2.0 * radius) * y) / sheight;

            c = a + b * I;
            z = 0.0;
            int k;

            for (k = 0; k < max_iterations; ++k)
            {
                z = ((z*z) + c);

                if (cabs(z) >= 2.0)
                {
                    break;
                }
            }
            
            set_gradient_color(k, max_iterations);
            G_point(x, y);
        }
    }
    
    double click[2];
    printf("Click to zoom in (remaining zoom ins: %d)\n", (int)*depth);
    G_wait_click(click);
    
    //Convert click coordinates to complex plane coordinates
    ORIGIN[0] = ORIGIN[0] - radius + ((2.0 * radius) * click[0]) / swidth;
    ORIGIN[1] = ORIGIN[1] - radius + ((2.0 * radius) * click[1]) / sheight;
    
    //Zoom in by factor of 2
    double new_radius = radius / 2.0;
    
    (*depth)--;
    mandle_zoom(new_radius, depth);
};

double new_window_dim()
{   
    double h[2];
    double p[2];
    G_wait_click(h);
    G_wait_click(p);
    
    ORIGIN[0] = ORIGIN[0] -radius + ((2.0 * radius) * h[0]) / swidth;
    ORIGIN[1] = ORIGIN[1] -radius + ((2.0 * radius) * h[1]) / sheight;
    
    double radius;
    double a = p[0] - ORIGIN[0];
    double b = p[1] - ORIGIN[1];
    radius = sqrt(((a*a) + (b*b)));
    return radius;
};
