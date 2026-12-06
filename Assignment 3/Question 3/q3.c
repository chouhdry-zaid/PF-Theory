/*
Programmer:Zaid
Section:BS-AI-1A
ROLL-NO;26k-0015
Program details:3: POLYMORPHIC GEOMETRY ENGINE--Making the separate structs for each 
shape and then give them their members with its types and assign them values. After that, 
call them in a switch cased function by using void pointers and then cast them to point
a shape. And then we return its outputs(length, Area and parameter).
*/
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
//making structs for each shape
typedef struct Dot
{
    int type;
    float x;
    float y;
    /* data */
} dt;
typedef struct line
{
    int type;
    float x1;
    float y1;
    float x2;
    float y2;
    /* data */
} ln;
typedef struct Triangle
{
    int type;
    float x1;
    float y1;
    float x2;
    float y2;
    float x3;
    float y3;
    /* data */
} tri;
typedef struct rectangle
{
    int type;
    float x;
    float y;
    float width;
    float Height;
    /* data */
} rec;
// distance between two points
float dist(float xa, float ya, float xb, float yb) {
    return sqrt(pow(xb - xa, 2) + pow(yb - ya, 2));
}

float calculateProperty(void *shapePtr, int propertyType) {
    int shtype = *(int*)shapePtr;   // it is pointing the first value of struct 
    //swith is used which identify that which shape is to be pointing
    switch (shtype) {
    case 1: {   
        dt *d = (dt*)shapePtr;//shapeptr is adressing towards dot
        if (propertyType == 3)
            return dist(0, 0, d[0].x, d->y);
        return 0;   // a dot has no area or perimeter
    }
    case 2: {   // Line
        ln *l = (ln*)shapePtr;
        if (propertyType == 2)
            return dist(l->x1, l->y1, l->x2, l->y2); 
        if (propertyType == 3)
            return dist(0, 0, l->x1, l->y1);
        return 0;   
    }
    case 3: {   
        tri *t = (tri*)shapePtr;
        if (propertyType == 1) {
            float area = 0.5 * (t[0].x1 * (t->y2 - t->y3) +t->x2 * (t->y3 - t->y1) + t->x3 * (t->y1 - t->y2));
            return area;
        }
        if (propertyType == 2)
            return dist(t->x1, t->y1, t->x2, t->y2) +
                   dist(t->x2, t->y2, t->x3, t->y3) +
                   dist(t->x3, t->y3, t->x1, t->y1);
        if (propertyType == 3)
            return dist(0, 0, t->x1, t->y1);
        return 0;
    }
    case 4: {   
        rec *r = (rec*)shapePtr;
        if (propertyType == 1)
            return r->width * r->Height;
        if (propertyType == 2)
            return 2 * (r->width + r->Height);
        if (propertyType == 3)
            return dist(0, 0, r->x, r->y);//is a function calculate dis between 2 pts
        return 0;
    }
    default:
        return 0;
    }
}

int main(int argc,char *argv[]){
    //allocating memory for each struct and assigning values 
    dt *dot_str=malloc((sizeof(dt)));//having size of 1 struct 
    dot_str[0].x=0;
    dot_str[0].y=0;
    dot_str[0].type=1;
    ln *line_str=malloc((sizeof(ln)));//having size of 1 struct 
    line_str[0].x1=2;
    line_str[0].x2=2;
    line_str[0].y1=05;
    line_str[0].y2=5;
    line_str[0].type=2;
    tri *tri_str=malloc((sizeof(tri)));//having size of 1 struct 
    tri_str[0].x1=2;
    tri_str[0].x2=2;
    tri_str[0].x3=6;
    tri_str[0].y1=5;
    tri_str[0].y2=7;
    tri_str[0].y3=03;
    tri_str[0].type=3;
    rec *rec_str=malloc((sizeof(rec)));//having size of 1 struct 
    rec_str[0].x=1;
    rec_str[0].y=1;
    rec_str[0].width=6;
    rec_str[0].Height=7;
    rec_str[0].type=4;
    //easy to call in loop
    int *shapes[4];
    shapes[0]=dot_str;
    shapes[1]=line_str;
    shapes[2]=tri_str;
    shapes[3]=rec_str;
    //we use * because it is pointing the first character of each string(act as 2d string array)
    int *Name[]={"Dot","Line","triangle","Rectangle"};
    for (int i = 0; i <4; i++)
    {
        printf("%s \n",Name[i]);
        printf("Distance:%f \n",calculateProperty(shapes[i],3));
        printf("Area:%f \n",calculateProperty(shapes[i],1));
        printf("Parameter:%f \n",calculateProperty(shapes[i],2));
        /* code */
    }
    



}