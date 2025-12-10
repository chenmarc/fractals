#include  "FPToolkit.c"
#include <stdio.h>
#include <math.h>
double x, y;
double PI = 3.14159265358979323846;

void rotate(double degrees);
void translate(double dx, double dy);
void scale(double sx, double sy);

//ifs functions (homemade)
void line(double r);
void square(double r);
void sierpinski(double r);
void triangle(double r);
void experiment(double r);
void koch_curve(double r);
void spiral_thing(double r);
void barnsleys_fern(double r);
void initials(double r);

int main(void)
{
	const int swidth = 800 ;
	const int sheight = 800 ;
	G_init_graphics(swidth,sheight) ; 
	//G_rgb(1.0, 1.0, 1.0); // White
	G_rgb(0.0, 0.0, 0.0); // Black
	G_clear();

    double r;

    //barnsley's squidward
    for(int i = 0; i < 500000; ++i)
    {
        r = drand48();
        barnsleys_fern(r);
        G_point( x * swidth, (y *sheight)-450);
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

void line(double r)
{
    if(r <0.5) // Rule 1
    {
        G_rgb(0.0,1.0,0.0);
        scale(0.5, 0.5);
    }
    else{ // Rule 2
        G_rgb(1.0,0.0,1.0);
        scale(0.5, 0.5);
        translate(0.5, 0.5);
    }
}

void square(double r)
{
    if(r < 0.25) // Rule 1
    {
        G_rgb(0.0,1.0,0.0);
        scale(0.5, 0.5);
    }
    else if(r <0.5){ // Rule 2
        G_rgb(1.0,0.0,1.0);
        scale(0.5, 0.5);
        translate(0.0, 0.5);
    }
    else if (r < 0.75){ // Rule 3
        G_rgb(1.0,0.0,0.0);
        scale(0.5, 0.5);
        translate(0.5, 0.0);
    }
    else{
        G_rgb(.0,0.0,1.0);
        scale(0.5, 0.5);
        translate(0.5, 0.5);
    }
}

void sierpinski(double r)
{
    if(r < 0.25) // Rule 1
    {
        G_rgb(0.0,1.0,0.0);
        scale(0.5, 0.5);
    }
    else if(r <0.5){ // Rule 2
        G_rgb(1.0,0.0,1.0);
        scale(0.5, 0.5);
        translate(0.0, 0.5);
    }
    else if (r < 0.75){ // Rule 3
        G_rgb(1.0,0.0,0.0);
        scale(0.5, 0.5);
        translate(0.5, 0.0);
    }
    /*else{
        G_rgb(.0,0.0,1.0);
        scale(0.5, 0.5);
        translate(0.5, 0.5);
    }*/
}

void triangle(double r)
{
    if(r < 0.25) // Rule 1
    {
        G_rgb(0.0,1.0,0.0);
        scale(0.5, 0.5);
    }
    else if(r <0.5){ // Rule 2
        G_rgb(1.0,0.0,1.0);
        scale(0.5, 0.5);
        translate(0.0, 0.5);
    }
    else if (r < 0.75){ // Rule 3
        G_rgb(1.0,0.0,0.0);
        scale(0.5, 0.5);
        translate(0.5, 0.0);
    }
    else{
        G_rgb(.0,2.0,3.0);
        scale(0.5, 0.5);
        rotate(180);
        translate(0.5, 0.5);
    }
}

void experiment(double r)
{
    if(r < 0.33) // Rule 1
    {
        G_rgb(0.0,1.0,0.0);
        scale(0.66, 0.3);
        rotate(320);
    }
    else if(r <0.66){ // Rule 2
        G_rgb(0.3,1.0,0.0);
        scale(0.3, 0.66);
        rotate(220);
        translate(0.0, 0.3);
    }
    else if (r < 0.75){ // Rule 3
        G_rgb(1.0,0.0,0.2);
        scale(0.7, 0.66);
        rotate(120);
        translate(0.8, 0.9);
    }
    else{
        G_rgb(.0,2.0,3.0);
        scale(0.5, 0.5);
        rotate(180);
        translate(0.5, 0.3);
    }
}

void koch_curve(double r)
{
    if(r < 0.25) // Rule 1
    {
        G_rgb(0.5,0.8,3.0);
        scale(1.0/3.0, 1.0/3.0);
    }
    else if(r < 0.5){ // Rule 2
        G_rgb(0.9,0.0,0.4);
        scale(1.0/3.0, 1.0/3.0);
        rotate(60);
        translate(1.0/3.0, 0.0);
    }
    else if (r < 0.75){ // Rule 3
        G_rgb(0.0,0.5,0.2);
        scale(1.0/3.0, 1.0/3.0);
        rotate(-60); 
        translate(0.5, sqrt(3)/6.0);
    }
    else{
        G_rgb(0.0,0.2,0.9);
        scale(1.0/3.0, 1.0/3.0);
        translate(2.0/3.0, 0.0);
    }
}

void spiral_thing(double r)
{

    if(r < 0.01) // Rule 1
    {
        G_rgb(1.0,1.0,0.3);
        scale(0.0, 0.16);

    }
    else if(r < .85){ // Rule 2
        G_rgb(0.3,0.0,0.5);
        scale(0.95, 0.95);
        rotate(-20);
        translate(0.0, 0.3);
    }
    else if (r < 0.92){ // Rule 3
        G_rgb(0.5,0.5,0.3);
        scale(0.3, 0.3);
        rotate(89); 
        translate(0.0, 0.3);
    }
    else{
        G_rgb(0.0,1.0,0.0);
        scale(0.3, 0.3);
        rotate(92);
        translate(0.0, 0.1);
    }


}

void barnsleys_fern(double r)
{
    double x_new, y_new;
    if(r < 0.01) // Rule 1 (f1) - stem base (1% probability)
    {
        // xn+1 = 0
        // yn+1 = 0.16 * yn
        x_new = 0;
        y_new = 0.16 * y;
        
        G_rgb(1.0, 1.0, 0.3);
    }
    else if(r < 0.86) // Rule 2 (f2) - successively smaller copies of fern (85% probability)
    {
        // xn+1 = 0.85 * xn + 0.04 * yn
        // yn+1 = -0.04 * xn + 0.85 * yn + 1.6
        x_new = 0.85 * x + 0.04 * y;
        y_new = -0.04 * x + 0.85 * y + 1.6;
        
        G_rgb(0.3, 0.0, 0.5);
    }
    else if(r < 0.93) // Rule 3 (f3) - bottom left leaflet (7% probability)
    {
        // xn+1 = 0.2 * xn - 0.26 * yn
        // yn+1 = 0.23 * xn + 0.22 * yn + 1.6
        x_new = 0.2 * x - 0.26 * y;
        y_new = 0.23 * x + 0.22 * y + 1.6;
        
        G_rgb(0.5, 0.5, 0.3);
    }
    else // Rule 4 (f4) - bottom right leaflet (7% probability)
    {
        // xn+1 = -0.15 * xn + 0.28 * yn
        // yn+1 = 0.26 * xn + 0.24 * yn + 0.44
        x_new = -0.15 * x + 0.28 * y;
        y_new = 0.26 * x + 0.24 * y + 0.44;
        
        G_rgb(0.0, 1.0, 0.0);
    }
    
    // Update the current point coordinates
    x = x_new;
    y = y_new;
}

void initials(double r)
{

    if(r < (1.0/7.0)) //rule 1
    {
        G_rgb( 1.0, 1.0, 1.0);
        scale(10.0/20.0, 2.0/20.0);
        rotate(90.0);
        translate(2.0/20.0, 0.0);
    }
    else if(r < (2.0/7.0)){  //rule 2
        G_rgb( 1.0, 1.0, 1.0);
        scale(10.0/20.0, 2.0/20.0);
        rotate(90.0);
        translate(10.0/20.0, 0.0);
    } 
    else if (r < (3.0/7.0)){  //rule 3
        G_rgb( 1.0, 1.0, 1.0);
        scale(7.0/20.0, 2.0/20.0);
        translate(12.0/20.0, 0.0);
    }
    else if (r < (4.0/7.0)){  //rule 4
        G_rgb( 1.0, 1.0, 1.0);
        scale(6.0/20.0, 2.0/20.0);
        rotate(90.0);
        translate(14.0/20.0, 2.0/20.0);

    }
    else if (r < (5.0/7.0)){ 
        G_rgb(1.0, 1.0, 1.0);
        scale(7.0/20.0, 2.0/20.0);
        translate(12.0/20.0,8.0/20.0);
    }
    else if (r < (6.0/7.0)){ 
        G_rgb(1.0, 1.0, 1.0); 
        scale(6.0/20.0, 1.0/20.0);
        rotate(45.0);
        translate(6.0/20.0, 5.0/20.0);
    }
    else { 
        G_rgb(1.0, 1.0, 1.0); 
        scale(6.0/20.0, 1.0/20.0);
        rotate(-45);
        translate(1.0/20.0, 9.0/20.0);
    }
}

/*
    • No transformations should expand out of the screen
    • All transformations are a transformation of 'Mama'
    • Picture mama as 1 thing full screen, then scale and translate

*/
