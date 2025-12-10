#include "FPToolkit.c"
#include <math.h>

typedef struct Production
{
  char var ;
  char axiom[100] ;
  char rule[100] ;
} Production ;

Production prd[10] ;
int rule_num = 0 ;

char u[1000000], v[1000000] ;
double angle, gangle, flen ;
int depth ;

// Stack for turtle graphics (used for [ and ])
double xstack[1000], ystack[1000], anglestack[1000] ;
int stack_ptr = 0 ;

void levy_c_curve()
{
  gangle = 0 ;    // initial angle (start horizontal)
  angle = 45 ;    // angle change for '+' and '-'
  
  rule_num = 0 ;

  strcpy(prd[rule_num].axiom,"F") ;
  rule_num++ ;

  prd[rule_num].var = 'F' ;
  strcpy(prd[rule_num].rule,"+F--F+") ;
  rule_num++ ;
}

void print_string(char *u)
{
  int k ;
  k = 0 ;
  while(u[k] != '\0') {
    printf("%c",u[k]) ;
    k++ ;
  }
  printf("\n") ;
}

int find_rule(char s)
{
  int k ;
  for(k=1;k<rule_num;k++) {
    if(prd[k].var == s) { return k ; }
  }
  return -1 ;
}

void string_builder()
{
  int k, c, loc ;
  
  u[0] = '\0' ;
  strcat(u,prd[0].axiom) ;
  print_string(u) ;

  for(c=0;c<depth;c++) {
    v[0] = '\0' ;
    k = 0 ;
    while(u[k] != '\0') {
      
      loc = find_rule(u[k]) ;
      if(loc != -1) {
        strcat(v,prd[loc].rule) ;
      }
      else 
      {
        char temp[2] ;
        temp[0] = u[k] ;  
        temp[1] = '\0' ;
        strcat(v,temp) ;
      }
      
      k++ ;
    }
    strcpy(u,v) ;
    print_string(u) ;
    printf("\n") ;
  }
}

void autoplacer(int swidth, int sheight, double *p)
{
  // p[0] = start x, p[1] = start y, p[2] = flen
  
  double x = 0, y = 0 ;
  double current_angle = gangle * M_PI / 180.0 ;
  double minx = 0, maxx = 0, miny = 0, maxy = 0 ;
  
  // First pass: find bounding box
  int i = 0 ;
  while(u[i] != '\0') {
    switch(u[i]) {
      case 'F':
      case 'f':
        x += cos(current_angle) ;
        y += sin(current_angle) ;
        if(x < minx) minx = x ;
        if(x > maxx) maxx = x ;
        if(y < miny) miny = y ;
        if(y > maxy) maxy = y ;
        break ;
      case '+':
        current_angle += angle * M_PI / 180.0 ;
        break ;
      case '-':
        current_angle -= angle * M_PI / 180.0 ;
        break ;
    }
    i++ ;
  }
  
  // Calculate scale and position
  double width = maxx - minx ;
  double height = maxy - miny ;
  
  double margin = 50 ;
  double scale_x = (swidth - 2*margin) / width ;
  double scale_y = (sheight - 2*margin) / height ;
  flen = (scale_x < scale_y) ? scale_x : scale_y ;
  
  p[0] = margin - minx * flen ;  // start x
  p[1] = margin - miny * flen ;  // start y
  p[2] = flen ;                   // forward length
}

void string_interpreter()
{
  int swidth, sheight;
  swidth = 800;  sheight = 800;
  G_init_graphics(swidth,sheight);  
  
  // Gradient background
  for (int y = 0; y < sheight; y++) {
    double t = (double)y / (sheight - 1);
    double r = 0.2 + t * 0.5;
    double g = 0.3;
    double b = 0.8 - t * 0.7;
    G_rgb(r, g, b);
    G_line(0, y, swidth, y);
  }
  
  G_rgb(0.2, 0.2, 0.2);
  
  // Get placement parameters
  double p[3] ;
  autoplacer(swidth, sheight, p) ;
  
  double x = p[0] ;
  double y = p[1] ;
  flen = p[2] ;
  double current_angle = gangle * M_PI / 180.0 ;
  
  // Draw the curve
  int i = 0;
  while(u[i] != '\0') {
    switch(u[i]) {
      case 'F':  // Draw forward
        {
          double newx = x + flen * cos(current_angle) ;
          double newy = y + flen * sin(current_angle) ;
          G_line(x, y, newx, newy) ;
          x = newx ;
          y = newy ;
        }
        break;
        
      case 'f':  // Move forward without drawing
        x += flen * cos(current_angle) ;
        y += flen * sin(current_angle) ;
        break;
        
      case '-':  // Turn left
        current_angle -= angle * M_PI / 180.0 ;
        break;
        
      case '+':  // Turn right
        current_angle += angle * M_PI / 180.0 ;
        break;
        
      case '[':  // Push state
        xstack[stack_ptr] = x ;
        ystack[stack_ptr] = y ;
        anglestack[stack_ptr] = current_angle ;
        stack_ptr++ ;
        break;
        
      case ']':  // Pop state
        stack_ptr-- ;
        x = xstack[stack_ptr] ;
        y = ystack[stack_ptr] ;
        current_angle = anglestack[stack_ptr] ;
        break;
    }
    i++ ;
  }
  
  G_wait_key() ;
}

int main()
{
  printf("Please specify the level of depth for the l-system: ") ;
  scanf("%d",&depth) ;
  
  levy_c_curve() ;
  
  string_builder() ;
  string_interpreter() ;
}
