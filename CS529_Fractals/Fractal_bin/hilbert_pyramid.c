#include "FPToolkit.c"
#include <math.h>

double x, y, step;

void forward(double dx, double dy) {
    double nx = x + dx * step;
    double ny = y + dy * step;

    // Check if midpoint is inside triangle
    double mx = (x + nx) / 2;
    double my = (y + ny) / 2;

    // Triangle vertices: (100,100), (700,100), (400,600)
    // Check all three edges
    if (my > 100 &&
        my < 600 - fabs(mx - 400) * 1.667 &&  // Top edges
        mx > 100 && mx < 700) {                // Horizontal bounds
        G_line(x, y, nx, ny);
    }

    x = nx; y = ny;
}

void hilbert(int n, int rx, int ry) {
    if (n == 0) return;

    hilbert(n-1, ry, rx);
    forward(rx, ry);
    hilbert(n-1, rx, ry);
    forward(ry, rx);
    hilbert(n-1, rx, ry);
    forward(-rx, -ry);
    hilbert(n-1, -ry, -rx);
}

int main() {
    double sheight = 800;
    double swidth = 800;
    G_init_graphics(sheight, swidth);
    G_rgb(1, 1, 1); G_clear();
    // Gradient background
    for (int y = 0; y < sheight; y++) {
    double t = (double)y / (sheight - 1);
    double r = 0.8 + t * 0.0;  // Sandy beige to white/orange
    double g = 0.6 + t * 0.4;  // Sandy to bright
    double b = 0.4 + t * 0.6;  // Sandy to sky blue, then fade for orange tint
    G_rgb(r, g, b);
    G_line(0, y, swidth, y);
    }

    // Draw triangle
    G_rgb(0.8, 0.7, 0.5);
    G_fill_triangle(100, 100, 700, 100, 400, 600);
    G_rgb(0, 0, 0);
    G_triangle(100, 100, 700, 100, 400, 600);

    int level;
    printf("Level (0-50): ");
    scanf("%d", &level);

    // Generate curve over entire window
    step = 800.0 / (pow(2, level) - 1);
    x = 0; y = 0;
    G_rgb(0.0, 0.0, 0.0);
    hilbert(level, 1, 0);
    
    G_rgb(0, 0, 0);
    G_triangle(100, 100, 700, 100, 400, 600);

    G_display_image();
    G_wait_key();
    G_close();
}
