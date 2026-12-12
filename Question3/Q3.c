/*Name: Khairulnisa
Roll#: 26K-0025
Section: BAI_1A
Course: Programming Fundamentals
Question3: Polymorphic Geometry Engine*/



#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef struct {
    int type;
    float x, y;
} Dot;
typedef struct {
    int type;
    float x1, y1, x2, y2;
} Line;
typedef struct {
    int type;
    float x1, y1, x2, y2, x3, y3;
} Triangle;
typedef struct {
    int type;
    float x, y, side;
} Square;
typedef struct {
    int type;
    float x, y, width, height;
} Rectangle;

float calculateProperty(void *shapePtr, int propertyType)
{
	int type;
    float area, perimeter, a, b, c;
    type = *((int *)shapePtr);
    switch (type)
    {
        case 0: {
            Dot *d = (Dot *)shapePtr;
            if (propertyType == 3)
                return sqrt(d->x*d->x + d->y*d->y);
            return 0;
        }
        case 1:       {
            Line *l = (Line *)shapePtr;
			         if (propertyType == 2)            {
                return sqrt(
                    (l->x2-l->x1)*(l->x2-l->x1) +
                    (l->y2-l->y1)*(l->y2-l->y1)
                );
            }
			            if (propertyType == 3)
                return sqrt(l->x1*l->x1 + l->y1*l->y1);
            return 0;
        }
        case 2:
        {
            Triangle *t = (Triangle *)shapePtr;

            a = sqrt(pow(t->x2-t->x1, 2) +
                     pow(t->y2-t->y1, 2));
            b = sqrt(pow(t->x3-t->x2, 2) +
                     pow(t->y3-t->y2, 2));
            c = sqrt(pow(t->x1-t->x3, 2) +
                     pow(t->y1-t->y3, 2));
            perimeter = a + b + c;
            if (propertyType == 1)
            {
                return fabs(
                    t->x1*(t->y2-t->y3) +
                    t->x2*(t->y3-t->y1) +
                    t->x3*(t->y1-t->y2)
                ) / 2.0;
            }

            if (propertyType == 2)
                return perimeter;
            if (propertyType == 3)
                return sqrt(t->x1*t->x1 + t->y1*t->y1);
            return 0;
        }
        case 3:
        {
            Square *s = (Square *)shapePtr;
            if (propertyType == 1)
                return s->side * s->side;
            if (propertyType == 2)
                return 4 * s->side;
            if (propertyType == 3)
                return sqrt(s->x*s->x + s->y*s->y);
            return 0;
        }

        case 4:        {
            Rectangle *r = (Rectangle *)shapePtr;

            if (propertyType == 1)
                return r->width * r->height;
            if (propertyType == 2)
                return 2 * (r->width + r->height);
            if (propertyType == 3)
                return sqrt(r->x*r->x + r->y*r->y);
            return 0;
        }
    }
    return 0;
}

int main()
{
    void *shapes[5];
    int i;
    float value;
    shapes[0] = malloc(sizeof(Dot));
    if (shapes[0] == NULL)
        return 1;
    shapes[1] = malloc(sizeof(Line));
    if (shapes[1] == NULL)
        goto error;
    shapes[2] = malloc(sizeof(Triangle));
    if (shapes[2] == NULL)
        goto error;
    shapes[3] = malloc(sizeof(Square));
    if (shapes[3] == NULL)
        goto error;
    shapes[4] = malloc(sizeof(Rectangle));
    if (shapes[4] == NULL)
        goto error;
    Dot *d = (Dot *)shapes[0];
    d->type = 0;
    printf("Enter Dot x and y: ");
    scanf("%f %f", &d->x, &d->y);
    Line *l = (Line *)shapes[1];
 	l->type = 1;
	printf("Enter Line x1 y1 x2 y2: ");
    scanf("%f %f %f %f",
          &l->x1, &l->y1, &l->x2, &l->y2);
          
    Triangle *t = (Triangle *)shapes[2];
 t->type = 2;
 printf("Enter Triangle coordinates: ");
    scanf("%f %f %f %f %f %f",
          &t->x1, &t->y1,
          &t->x2, &t->y2,
          &t->x3, &t->y3);
    Square *s = (Square *)shapes[3];
 s->type = 3;
  printf("Enter Square x y side: ");
    scanf("%f %f %f", &s->x, &s->y, &s->side);
    Rectangle *r = (Rectangle *)shapes[4];
	 r->type = 4;
    printf("Enter Rectangle x y width height: ");
    scanf("%f %f %f %f",
          &r->x, &r->y, &r->width, &r->height);
    for (i = 0; i < 5; i++)
    {
        printf("\nShape %d:\n", i);
        value = calculateProperty(shapes[i], 1);
        printf("Area: %.2f\n", value);
        value = calculateProperty(shapes[i], 2);
        printf("Perimeter/Length: %.2f\n", value);
        value = calculateProperty(shapes[i], 3);
        printf("Distance from Origin: %.2f\n", value);
    }
    for (i = 0; i < 5; i++)
        free(shapes[i]);
	return 0;
	error:
for (i = 0; i < 5; i++)
        free(shapes[i]);

    printf("Memory allocation failed!\n");

    return 1;
}

