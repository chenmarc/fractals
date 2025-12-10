/*

Compilation command (to cat/head):

cc fractals.c  -lm  -lX11


HSL Color Scheme (like G_rgb)
G_hsl(hue, sat, light)
hue angle on color wheel, whill get modded by 360 (degree, 0-360)
light / sat paratmaters are percentages 0-100

*/

#include  "FPToolkit.c"
#include <stdio.h>
#include <math.h>
#include "pythagoras_tree.c"

//#include "lsystem4_skeleton2.c"

// Constants
#define PI 3.14159265358979323846
const int W = 1000;
const int H = 1000;

float startAngle = PI / 2;
float angle = 0;
float step = 0.0025;
float legth = 250;
int iterations = 8;

//Prototypes
int graph_paper(void);
int n_lines(void);
int birds_solar(void);
int iso_solar(void);
int my_line(void);
int sierpinski_triangle_wrapper(void);
int sierpinski_triangle(double a1, double b1, double a2, 
double b2, double a3, double b3, int *depth);
int falling_coyote(void);
int koch_curve(void);
//int pythagoras_tree(void);
//double absf(double q);


int main()
{

   /*
   
   must do these before you do 'almost' any other graphical tasks:
   
   - Creates interactive graphics frame
   int swidth, sheight;
   swidth = 400;  sheight = 600;
   G_init_graphics(swidth,sheight);  
   
   - clear the screen in a given color (white)
   
   G_rgb(1.0, 1.0, 1.0);
   G_clear();
   
   */

   int catch_result;
   catch_result = 0;

   //Solutions
   
   //1) Graph Paper
   //catch_result = graph_paper();
   
   //2) n-lines
   //catch_result = n_lines();

   //3) Bird's eye view of solar system
   //catch_result = birds_solar();

   //4) Isometric view of the solar system
   //catch_result = iso_solar();

   //5) My Line
   //catch_result = my_line();

   //6) Sierpinski Triangle
   //catch_result = sierpinski_triangle_wrapper();
   // Initialize graphics
   //G_init_graphics(W, H);
   
   catch_result = pythagoras_tree();

   // Wait for a key press before closing
   G_wait_key();
   
   // Close graphics
   G_close();
   
   //int key ;   
   //key =  G_wait_key() ; // pause so user can see results

   //G_save_image_to_file("demo.xwd");
   //G_save_to_bmp_file("demo.bmp") ;
   return 0;
}


// ===== Solution Functions =====

int graph_paper(void)
{

   int swidth, sheight;
   swidth = 400;  sheight = 600;
   G_init_graphics(swidth,sheight);
   G_rgb(1.0, 1.0, 1.0); 
   G_clear();

   
   double dimension;
   double width_gap;
   double height_gap;
   
   //Prompt for dimension
   printf("Enter a dimension for the graph paper:");
   scanf("%lf", &dimension);
  
   width_gap = swidth / dimension;
   height_gap = sheight / dimension;
   
   //Create grid based on dimension
   for(int i=0; i<dimension; ++i)
   {
      //Horizontal lines
      G_rgb (0.0, 0.0, 0.0); 
      G_line (0,(i*height_gap), swidth-1, (i*height_gap));
      
      //Vertical lines
      G_line ((i*width_gap), 0, (i*width_gap), sheight-1);
   }
   
   //Not sure how this shit works, \/ need to learn
   G_wait_click;
   int key ;   
   key =  G_wait_key() ; // pause so user can see results


   return 0;
};


int n_lines(void)
{
   double num_lines;
   double width_gap;
   double height_gap;
   int swidth, sheight;

   swidth = 400;  sheight = 600;
   G_init_graphics (swidth,sheight);  
   G_rgb(1.0, 1.0, 1.0);
   G_clear();
   
   printf("Enter the number of lines:");
   scanf("%lf", &num_lines);
  
   width_gap = swidth / num_lines;
   height_gap = sheight / num_lines;
   
   //Create n-lines display based on input
   for(int i=0; i<num_lines; ++i)
   {
      //Draw black lines from top left to innermost left
      G_rgb (0.0, 0.0, 0.0); 
      G_line (0,((sheight)-((height_gap*i)+height_gap)), ((width_gap*i) + width_gap), 0);
   }

   return 0;
};


//Birds Eye View of the Solar System
int birds_solar(void)
{
   double p[2], q[2];
   
   int swidth, sheight;
   swidth = 600;  sheight = 600;
   G_init_graphics(swidth,sheight);  
   G_rgb(0.0, 0.0, 0.0);
   G_clear();
   
   //Draw Sun
   G_rgb(1.0, 1.0, 0.0);
   G_fill_circle(300.0,300.0, 30.0);
   G_wait_click(p);
   //Draw Earth above the sun, wait for click
   G_rgb(0.0, 0.7, 0.5);
   G_fill_circle(300.0, 450.0, 10.0);
   G_wait_click(p);
   
   //Draw the moon above Earth
   G_rgb(0.7, 0.7, 0.7);
   G_fill_circle(300.0, 500.0, 5.0);
   G_wait_click(p);
   
   //Have Earth rotate counter clockwise about the sun's origin
   // + have moon rotate about Earth's origin
   
   // Constants
   double sun_x = 300.0;
   double sun_y = 300.0;
   double earth_radius = 150.0;  // Distance from sun to earth
   double moon_radius = 50.0;    // Distance from earth to moon
   
   // Angles for earth and moon (in radians)
   double earth_angle = 0.0;
   double moon_angle = 0.0;
   
   // Earth and moon positions
   double earth_x, earth_y, moon_x, moon_y;
   
   // Define PI since we're not including math.h
   
   // Total clicks for one full rotation of earth around sun
   int total_clicks = 100;
   // Angle increment for each click
   double earth_angle_increment = 2 * PI / total_clicks;
   // Moon rotates 12 times faster
   double moon_angle_increment = 12 * earth_angle_increment;
   
   int i;
   for (i = 0; i < total_clicks; i++) {
      // Clear the screen except for the sun
      G_rgb(0.0, 0.0, 0.0);
      G_clear();
      
      // Redraw the sun
      G_rgb(1.0, 1.0, 0.0);
      G_fill_circle(sun_x, sun_y, 30.0);
      
      // Calculate new earth position
      earth_x = sun_x + earth_radius * cos(earth_angle);
      earth_y = sun_y + earth_radius * sin(earth_angle);
      
      // Draw earth
      G_rgb(0.0, 0.7, 0.5);
      G_fill_circle(earth_x, earth_y, 10.0);
      
      // Calculate new moon position relative to earth
      moon_x = earth_x + moon_radius * cos(moon_angle);
      moon_y = earth_y + moon_radius * sin(moon_angle);
      
      // Draw moon
      G_rgb(0.7, 0.7, 0.7);
      G_fill_circle(moon_x, moon_y, 5.0);
      
      // Update angles for next iteration (counter-clockwise)
      earth_angle += earth_angle_increment;
      moon_angle += moon_angle_increment;
      
      // Wait for a click to advance
      G_wait_click(p);
   }
   
   return 0;
}


//Isometric View of the Solar System
int iso_solar(void)
{
   double p[2];
   int swidth, sheight;
   swidth = 600;  sheight = 600;
   G_init_graphics(swidth,sheight);  
   G_rgb(0.0, 0.0, 0.0);
   G_clear();
   
   // Define PI since we're not including math.h
   
   double sun_x = 300.0;
   double sun_y = 300.0;
   double earth_radius = 150.0;  // Distance from sun to earth
   double moon_radius = 50.0;    // Distance from earth to moon
   
   // Object sizes
   double sun_size = 80.0;
   double earth_size = 30.0;
   double moon_size = 5.0;
   
   // Angles for earth and moon (in radians)
   // Start earth to the right of the sun (0 degrees in unit circle)
   double earth_angle = 0.0;
   // Start moon to the right of the earth
   double moon_angle = 0.0;
   
   // Earth and moon positions
   double earth_x, earth_y, moon_x, moon_y;
   
   // Total clicks for one full rotation of earth around sun
   int total_clicks = 100;
   // Angle increment for each click
   double earth_angle_increment = 2 * PI / total_clicks;
   // Moon rotates 12 times faster
   double moon_angle_increment = 12 * earth_angle_increment;
   
   // Draw initial positions
   
   // Calculate initial earth position
   earth_x = sun_x + earth_radius * cos(earth_angle);
   earth_y = sun_y;  // Keep y constant for horizontal orbit
   
   // Calculate initial moon position
   moon_x = earth_x + moon_radius * cos(moon_angle);
   moon_y = earth_y;  // Keep y constant for horizontal orbit
   
   // Draw in correct order: moon, earth, sun
   // Draw moon
   G_rgb(0.7, 0.7, 0.7);
   G_fill_circle(moon_x, moon_y, moon_size);
   
   // Draw earth
   G_rgb(0.0, 0.7, 0.5);
   G_fill_circle(earth_x, earth_y, earth_size);
   
   // Draw sun
   G_rgb(1.0, 1.0, 0.0);
   G_fill_circle(sun_x, sun_y, sun_size);
   
   G_wait_click(p);
   
   int i;
   for (i = 0; i < total_clicks; i++) {
      // Clear the screen
      G_rgb(0.0, 0.0, 0.0);
      G_clear();
      
      // Update angles for this iteration (counter-clockwise)
      earth_angle += earth_angle_increment;
      moon_angle += moon_angle_increment;
      
      // Calculate new earth position - for horizontal orbit, we'll use:
      // x changes with cos(angle)
      // y changes with a scaled sin(angle) to create oval/elliptical appearance
      earth_x = sun_x + earth_radius * cos(earth_angle);
      // For isometric view, we'll use a smaller y variation to create the illusion of horizontal orbit
      earth_y = sun_y + earth_radius * 0.3 * sin(earth_angle);
      
      // Calculate new moon position relative to earth
      moon_x = earth_x + moon_radius * cos(moon_angle);
      moon_y = earth_y + moon_radius * 0.3 * sin(moon_angle);
      
      // Determine drawing order based on positions
      // We need to draw from back to front so overlaps appear correct
      
      // Calculate z-order (depth) for sun, earth, and moon
      // For horizontal orbits, the y-position determines what's in front
      // Objects with lower sin value of their angle are "behind"
      double earth_depth = sin(earth_angle);
      double moon_depth = sin(moon_angle);
      
      // Draw objects in order from back to front
      // This ensures proper overlap
      
      // Draw moon first (it will be behind earth when necessary)
      G_rgb(0.7, 0.7, 0.7);
      G_fill_circle(moon_x, moon_y, moon_size);
      
      // Draw earth (it will be behind sun when necessary)
      G_rgb(0.0, 0.7, 0.5);
      G_fill_circle(earth_x, earth_y, earth_size);
      
      // Draw sun last (it's always on top in this simple model)
      G_rgb(1.0, 1.0, 0.0);
      G_fill_circle(sun_x, sun_y, sun_size);
      
      // Wait for a click to advance
      //G_wait_click(p);
      G_wait_key;
   }
   
   return 0;
}

// G_line
int my_line(void)
{
    
    /*Point Slope Form
    int swidth, sheight;
    swidth = 800;  sheight = 800;
    G_init_graphics(swidth,sheight);  
    G_rgb(0.0, 0.0, 0.0);
    G_clear();
    G_rgb(1.0, 1.0, 1.0);
    
    double p0[2];
    double p1[2];

    G_wait_click(p0);
    G_wait_click(p1);
    
    double x0 = p0[0];
    double y0 = p0[1];
    double x1 = p1[0];
    double y1 = p1[1];

    G_fill_circle(x0, y0, 5.0);
    G_fill_circle(x1, y1, 5.0);

    double b, m;
    m = (y1-y0) / (x1-x0);
    b = (y0 - (m *x0));

    if(x0 > x1)
    {
      double tempx, tempy;
      tempx = x0;
      tempy = y0;
      x0 = x1;
      y0 = y1;
      x1 = tempx;
      y1 = tempy;
    }

    double x, y;

    double diff = x1-x0;
    double t = 1000; //Step
    double gap = diff /t;

    for(double i=x0; i<=x1; i+=gap)
    {
         x = i;
         y = m*x +b;
         G_point(x, y);
    }

    G_wait_key();*/

    // Parametric Version
    // (Linear Blend)


    int swidth, sheight;
    swidth = 800;  sheight = 800;
    G_init_graphics(swidth,sheight);  
    G_rgb(0.0, 0.0, 0.0);
    G_clear();
    G_rgb(1.0, 1.0, 1.0);
    
    double p0[2];
    double p1[2];

    G_wait_click(p0);
    G_wait_click(p1);
    
    double x0 = p0[0];
    double y0 = p0[1];
    double x1 = p1[0];
    double y1 = p1[1];

    G_fill_circle(x0, y0, 5.0);
    G_fill_circle(x1, y1, 5.0);

    double dx = x1-x0;
    double dy = y1- y0;
    double t = 0.1;
    double l = sqrt(dx*dx + dy*dy); //hypot
    for(double t = 0; t <= 1; t+=0.01)
    {
         double x = x0 + (t*dx);
         double y = y0 + (t*dy);

         G_point(x, y);
    }

    G_wait_key();
   return 0;
}


int sierpinski_triangle_wrapper(void)
{
   //Let user supply 'depth' of sierpinski triangle
   int depth;  
   printf("Enter a depth for the sierpinski triangle:");
   scanf("%d", &depth);
   
   int swidth, sheight;
   swidth = 800;  sheight = 800;
   G_init_graphics(swidth,sheight);  
   G_rgb(0.0, 0.0, 0.0);
   G_clear();

   //Case 1: User chooses 3 points 
   /*gather 3 Initial points (pairs of coordinates)
   double p0[2];
   double p1[2];
   double p2[2];
   G_rgb(0.0, 1.0, 0.0);
   G_wait_click(p0);
   G_fill_circle(p0[0], p0[1], 5.0);
   G_wait_click(p1);
   G_fill_circle(p1[0], p1[1], 5.0);
   G_wait_click(p2);
   G_fill_circle(p2[0], p2[1], 5.0);
   G_rgb(0.0, 1.0, 0.0);
   
   G_line(p0[0], p0[1],p1[0], p1[1]);
   G_line(p1[0], p1[1], p2[0], p2[1]);
   G_line(p2[0], p2[1], p0[0], p0[1]);*/

   //Case 2: Equilateral triangle
   G_rgb(0.0, 1.0, 0.0);
   
   //points for lines
   double a1, b1, a2, b2, a3, b3;
   a1 = 200.0;
   b1 = 200.0;
   a2 = 600.0;
   b2 = 200.0;
   a3 = 400.0;
   b3 = 563.4;

   G_fill_circle(a1, b1, 4.0); //lower left
   G_fill_circle(a2, b2, 4.0); //lower right
   G_fill_circle(a3, b3, 4.0); //middle
   G_line(a1, b1, a2, b2);
   G_line(a2, b2, a3, b3);
   G_line(a3, b3, a1, b1);

   //make line segments, calculate children (midpoints)
   
   //Recursive function gets sent 3 points (pairs of coordinates) & depth
   //these points are the midpoints

   //Could do fill triangles instead
   //Could write separate function to draw triangle and just call that with points?
   // Try and make an equilateral triangle
   //find midpoints and draw three new triangles (middle is new)

   double midpoint1, midpoint2, midpoint3;

   double midx, midy;
   midx = (a2-a1);
   midy = b1;
   midpoint1 = G_point(midx, midy);  //bottom side
   G_fill_circle(midx, midy, 4.0);  //bottom side
   
   //Left midpoint
   double leftx = (((a2-a1) +a1)/2.0);
   double lefty = ((sqrt(3.0) * (leftx-a1)) +b1);
   midpoint2 = G_point(leftx, lefty);  
   G_fill_circle(leftx, lefty, 4.0);  
   
   //Right midpoint
   double quarter_side = (a2 - ((a2+a1)/2.0)) / 2.0;
   double rightx = ((a2+a1)/2.0) + quarter_side;
   double righty = ((sqrt(3.0) * quarter_side)) + b2;
   midpoint3 = G_point(rightx, righty);
   G_fill_circle(rightx, righty, 4.0);

   //draw lines
   G_line(leftx, lefty, rightx, righty);
   G_line(rightx, righty, midx, midy);
   G_line(midx, midy, leftx, lefty);

   //G_fill_circle(a3-a1, b1, 6.0); //currently wrong, want midpoint

   G_wait_key();
   int result = sierpinski_triangle(a1/2.0, b1/2.0, a2/2.0, b2/2.0, a3/2.0, b3/2.0, &depth);

   

   return 0;
}

int sierpinski_triangle(double a1, double b1, double a2, 
double b2, double a3, double b3, int *depth)
{
   //base case is check depth
   if(!depth)
   {
      return 0;
   }
   
   *depth = (*depth - 1);

   return 0;
}


int falling_coyote(void)
{
   //Create coyote polygon in center (point array)

   //move to origin (subtract values from all)

   //multiply all points by scale factor (percent, less than 1)
   
   //rotate

   //translate back to origin of window & draw

   return 0;
}

int koch_curve(void)
{
   //See photos
   return 0;
}

/* int pythagoras_tree(void)
{
   //Essentially showing pythagorean theorem over & over (squares off sides of triange)
	
	// set dimensions
	const int swidth = 800 ;
	const int sheight = 800 ;
	G_init_graphics (swidth,sheight) ; 

	// clear the screen in a given color
	G_rgb(1.0, 1.0, 1.0); // light gray
	G_clear();
	G_rgb(0.3, 0.5, 0.7);

	// two points the user chooses and draw line between them
	double p0[2], p1[2] ;
	G_wait_click(p0) ;
	G_fill_circle(p0[0], p0[1], 2) ;
	G_wait_click(p1);
	G_fill_circle(p1[0], p1[1], 2) ;
	G_line(p0[0],p0[1], p1[0], p1[1]) ;

	// calculate p2
	double p2[2];
	p2[1] = p0[1];
	p2[0] = p1[0];
	G_fill_circle(p2[0], p2[1],2) ;
	G_line(p0[0], p0[1], p2[0], p2[1]) ;
	G_line(p1[0], p1[1], p2[0], p2[1]) ;

	// calculate length a and b
	double a = p1[1] - p0[1];
	double b = p1[0] - p0[0];

	// calculate points for box a
	int numxy = 4;
	double ax[numxy];
	double ay[numxy];
	ax[0] = p2[0];									ay[0] = p2[1];
	ax[1] = p1[0];  								ay[1] = p1[1];
	ax[2] = ax[1] + absf(ay[1]-ay[0]);	ay[2] = ay[1];
	ax[3] = ax[2]; 									ay[3] = ay[0];
	Gi_rgb (38, 130, 142);
	G_fill_polygon(ax, ay, numxy);
	
	// calculate points for box b
	double bx[numxy];
	double by[numxy];
	bx[0] = p0[0];									by[0] = p0[1];
	bx[1] = p2[0];  								by[1] = p2[1];
	bx[2] = bx[1];									by[2] = by[1] - absf(bx[1]-bx[0]);
	bx[3] = bx[0]; 									by[3] = by[2];
	Gi_rgb (49,104, 142) ;
	G_fill_polygon(bx, by, numxy);

	// calculate points for box c
	double cx[numxy];
	double cy[numxy];
	cx[0] = p0[0];									cy[0] = p0[1];
	cx[1] = p1[0];									cy[1] = p1[1];
	cx[2] = cx[1] - a;							cy[2] = cy[1] + b;
	cx[3] = cx[0] - a;							cy[3] = cy[0] + b;
	Gi_rgb (62, 74, 137) ;
	G_fill_polygon(cx, cy, numxy);



	//===============================================
	
	int key ;   
	key =  G_wait_key() ; // pause so user can see results

	// save file

   return 0;
}

double absf(double q){
	return q < 0 ? -q : q; 
}
*/
