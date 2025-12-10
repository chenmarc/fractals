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


void mandle(void);
void mandle_zoom(double radius, double * depth);
double new_window_dim();

int main(void)
{
	G_init_graphics(swidth,sheight) ; 
	G_rgb(1.0, 1.0, 1.0); // White
	//G_rgb(0.0, 0.0, 0.0); // Black
	G_clear();

    //mandle();
    double depth;
    printf("Enter a depth for the number of zoom ins:");
    scanf("%le", &depth);
    
    mandle_zoom(radius, &depth);

    G_wait_key();

    return 0;
}

//Takes new center point and new radius point
void mandle()
{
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
                    G_rgb(0.0,0.0,1.0);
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
    if(!depth) return;

    for (double x =0.0; x < swidth; ++x)
    {
        for (double y = 0.0; y < sheight; ++y)
        {

            a = ORIGIN[0] -radius + ((2.0 * radius) * x) / swidth;
            b = ORIGIN[1] -radius + ((2.0 * radius) * y) / sheight;

            c = a + b * I;
            z = 0.0;
            G_rgb(0.0,0.0,0.0);

            for (int k = 0; k < 200; ++k)
            {
                z = ((z*z) + c);

                if (cabs(z) >= 2.0)
                {
                    G_rgb(0.0,0.0,1.0);
                    break;
                }
            }
            
            G_point(x, y);
        }
    }
    G_wait_key();
    double new_radius;
    new_radius = new_window_dim();
    --depth;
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

/* 
    • compute distance on two clicks (first click is center second click establishes how big)
    • calculate radius, generate circle, new window is square that bounds circle
    • regenerate fractal 
 */