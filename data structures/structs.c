/*
Structs - key code & terms
- structure 
    - A custom container that holds multiple realted variables of different types
    (heterogenous)
*/

#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#define XMAX 10
#define YMAX 10

// define a structure
typedef struct {
    char name[50]; // each variable is a member of the strucrture 
    int age;
    float gpa;
    bool isFullTime;
}Student;

typedef struct{
    char brand[25];
    char model[50];
    int topSpeed;
    float price;
}Car;

typedef struct {
    double x;
    double y;
}Point;

typedef struct {
    Point pt1;
    Point pt2;
}Rect;

void printStudentInfo(Student student);
double dist(Point p, Point q);
Point makepoint(double x, double y);
void pointMain(void);

int main() {
    pointMain();
    return 0;
}

void pointMain() {
    Point a = { 4, 3 };
    /* We can initialise a struct by following the definition with a list
    of initialisers one for each struct member */
    Point origin = { 0, 0 };
    /* We refer to struct members in expressions using dot notation */
    printf("Origin: (%d,%d)\n", origin.x, origin.y);
    printf("Distance from (%.2f,%.2f) to (%.2f,%.2f) is %.2f\n", 
        origin.x, origin.y, 
        a.x, a.y, 
        dist(origin, a)
    );

    printf("---- creating structures with other structures as members ----\n");
    Rect screen; 
    Point middle;
    
    screen.pt1 = makepoint(0,0); 
    screen.pt2 = makepoint(XMAX,YMAX); 
    middle = makepoint((screen.pt1.x + screen.pt2.x) / 2, 
                       (screen.pt1.y + screen.pt2.y) / 2);
    
    printf("---- pointers to structures ----\n");
    /* When structures are very large it is more efficient to pass pointers to  
    strucutres as arguments rather than entire copies of the strucuture */  
    Point *p = &origin; // Pointer variable to the geometric origin
    /* When pointers are used the operator -> can access members directly instead of having
    to use the dereference operator (*p).x to access the x coordinate for example */
    printf("Accessing origin coordinates via a pointer: (%.2f, %.2f)\n", p->x, p->y);
}

void printStudentInfo(Student student) {
    printf("Name: %s\n", student.name);
    printf("Age: %d\n", student.age);
    printf("GPA: %.1f\n", student.gpa);
    printf("Full time: %s\n", (student.isFullTime) ? "true" : "false");
    printf("\n");
}

/* Computes the distance between two points */
double dist(Point p, Point q) {
    double dx = q.x - p.x;
    double dy = q.y - p.y;
    return sqrt(dx*dx+dy*dy);
}

/* Creates a point structure from two coordinates */
Point makepoint(double x, double y) {
    Point temp; 
    temp.x = x;
    temp.y = y;
    return temp;
}

/* Performs componentwise addition of p with q */
Point addpoint(Point p, Point q) {
    p.x += q.x;
    p.y += q.y;
    return p;
}
