#include  "FPToolkit.c"
#include <stdio.h>
#include <math.h>
double x, y;
double PI = 3.14159265358979323846;

void rotate(double degrees);
void translate(double dx, double dy);
void scale(double sx, double sy);

//ifs function
void barnsleys_fern(double r);
void draw_background(double r);

int main(void)
{
	const int swidth = 800 ;
	const int sheight = 800 ;
	G_init_graphics(swidth,sheight) ; 
	//G_rgb(0.0, 0.0, 0.0); // Black
    G_rgb(1.0, 1.0, 1.0);
    G_clear();


    double r;
    draw_background(r);

    for(int i = 0; i < 5000000; ++i)
    {
        r = drand48();
        barnsleys_fern(r);
        // Adjusted centering - shift more to the left
        double px = x * 140 + 400;  // center at 400 (middle of 800)
        double py = y * 75 + 50;
        G_point(px, py);
    }

    G_wait_key();

    return 0;
}

void translate(double dx, double dy)
{
    x = x + dx;
    y = y + dy;
}

void scale(double sx, double sy)
{
    x = (sx * x);
    y = (sy * y);
}

void rotate(double degrees)
{
    double radians, c, s, temp;

    radians = (degrees * (PI / 180));

    c = cos(radians);
    s = sin(radians);

    temp = (c * x) - (s * y);
    y = (s * x) + (c * y);

    x = temp;
}

void draw_background(double r)
{

    for(int y = 0; y < 800; y++) {
        double t = y / 800.0;
        if(t < 0.5) {  // Bottom to middle: dark green to white
            double s = t * 2.0;
            G_rgb(s, 0.2 + 0.8*s, s);
        } else {  // Middle to top: white to blue
            double s = (t - 0.5) * 2.0;
            G_rgb(1.0 - 0.7*s, 1.0 - 0.3*s, 1.0);
        }
        G_line(0, y, 800, y);
    }
    return;
}

void barnsleys_fern(double r)
{
    double x_new, y_new;
    
    if(r < 0.01) // Rule 1 - stem base
    {
        x_new = 0;
        y_new = 0.16 * y;
        G_rgb(0.3, 0.0, 0.05);
    }
    else if(r < 0.86) // Rule 2 - main fern
    {
        x_new = 0.85 * x + 0.04 * y;
        y_new = -0.04 * x + 0.85 * y + 1.6;
        G_rgb(0.5, 0.0, 0.1);
    }
    else if(r < 0.93) // Rule 3 - left leaflet
    {
        x_new = 0.2 * x - 0.26 * y;
        y_new = 0.23 * x + 0.22 * y + 1.6;
        G_rgb(0.6, 0.05, 0.15);
    }
    else // Rule 4 - right leaflet
    {
        x_new = -0.15 * x + 0.28 * y;
        y_new = 0.26 * x + 0.24 * y + 0.44;
        G_rgb(0.4, 0.0, 0.08);
    }
    
    x = x_new;
    y = y_new;
}

/*
    • No transformations should expand out of the screen
    • All transformations are a transformation of 'Mama'
    • Picture mama as 1 thing full screen, then scale and translate

*/
