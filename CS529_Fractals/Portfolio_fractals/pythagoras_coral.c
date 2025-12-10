#include <stdio.h>
#include <math.h>
#include "FPToolkit.c"

double r;

// Function prototype
int pythagoras_coral(double p0[], double p1[], int depth);

int main(void)
{
    // Set dimensions
    int swidth = 800;
    int sheight = 800;
    G_init_graphics(swidth, sheight);
    
    // Simple blue background
    //G_rgb(0.0, 0.5, 0.8);  // Ocean blue
    //G_clear();
    
    /* Gradient background
    for (int y = 0; y < sheight; y++) {
        double t = (double)y / (sheight - 1);
        double r = 0.2 + t * 0.5;
        double g = 0.3;
        double b = 0.8 - t * 0.7;
        G_rgb(r, g, b);
        G_line(0, y, swidth, y);
    }*/
    // Gradient background
for (int y = 0; y < sheight; y++) {
    double t = (double)y / (sheight - 1);
    double r = 0.3 + t * 0.4;  // More purple to bright aqua red component
    double g = 0.1 + t * 0.8;  // Low to very high green component
    double b = 0.6 + t * 0.4;  // Strong blue to very bright blue
    G_rgb(r, g, b);
    G_line(0, y, swidth, y);
    }
    // Get depth from user
    int depth;
    printf("Specify a depth for the Coral (try 10-12): ");
    scanf("%d", &depth);
    
    // Define starting points for the base
    //double p0[2] = {350, 100};  // Bottom left
    //double p1[2] = {450, 100};  // Bottom right
    double p0[2] = {313, 10};  // Bottom left
    double p1[2] = {433, 10};  // Bottom right
    
    // Start the recursive coral generation
    pythagoras_coral(p0, p1, depth);
    
    // Wait for key press before closing
    int key = G_wait_key();
    
    return 0;
}

// Recursive Coral function
int pythagoras_coral(double p0[], double p1[], int depth)
{
    // Base case
    if (depth <= 0) {
        return 0;
    }
    
    // Calculate p2 and p3 for the square
    double dx = p1[0] - p0[0];
    double dy = p1[1] - p0[1];
    
    double p2[2] = {p1[0] - dy, p1[1] + dx};
    double p3[2] = {p0[0] - dy, p0[1] + dx};
    
    // Draw the coral segment (square)
    double sx[4] = {p0[0], p1[0], p2[0], p3[0]};
    double sy[4] = {p0[1], p1[1], p2[1], p3[1]};
    
    // Coral colors - varying shades of salmon/pink/coral
    double color_variation = (double)depth / 12.0;  // Normalize depth
    G_rgb(1.0, 0.4 + 0.3 * color_variation, 0.4 + 0.2 * color_variation);
    G_fill_polygon(sx, sy, 4);
    
    // Calculate the branching point 
    //RANDOM TEST
    double f = 0.42;
    r = drand48();
    if (r < 0.5)
    {
        f = f + r;
    }//END RANDOM TEST

    double xm = p3[0] + f * (p2[0] - p3[0]);
    double ym = p3[1] + f * (p2[1] - p3[1]);
    
    // Calculate q point
    double g = sqrt(f * (1 - f));
    double xq = xm - g * (p2[1] - p3[1]);
    double yq = ym + g * (p2[0] - p3[0]);
    
    // Recursive calls for left and right branches
    if (depth > 1) {
        double left_p0[2] = {p3[0], p3[1]};
        double left_p1[2] = {xq, yq};
        pythagoras_coral(left_p0, left_p1, depth - 1);
        
        double right_p0[2] = {xq, yq};
        double right_p1[2] = {p2[0], p2[1]};
        pythagoras_coral(right_p0, right_p1, depth - 1);
    }
    
    return 1;
}
