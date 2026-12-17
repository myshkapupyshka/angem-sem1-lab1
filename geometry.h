#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <stdbool.h>

#define WIDTH 40
#define HEIGHT 20
#define COLOR '*'
#define BORDER '#'
#define EMPTY '.'
#define MAX_VERTICES 8

typedef struct Point {
    int x;
    int y;
} Point;

bool isValidPixel(Point point);
void setPixel(char grid[HEIGHT][WIDTH], Point p, char color);
void clearGrid(char grid[HEIGHT][WIDTH]);
void printGrid(char grid[HEIGHT][WIDTH]);
int countPixels(char grid[HEIGHT][WIDTH], char color);

void drawLine(char grid[HEIGHT][WIDTH], Point start, Point end);
void drawDDA(char grid[HEIGHT][WIDTH], Point start, Point end);
void drawTriangle(char grid[HEIGHT][WIDTH], Point p1, Point p2, Point p3);
void drawPoligon(char grid[HEIGHT][WIDTH], const Point vertices[], int vertexCount);
void compareAlg(char grid[HEIGHT][WIDTH], char gridDDA[HEIGHT][WIDTH], Point start, Point end);

void floodfill(char grid[HEIGHT][WIDTH], Point point);
void floodfillStack(char grid[HEIGHT][WIDTH], Point point, int connectivity);
void scanlineFill(char grid[HEIGHT][WIDTH], const Point vertices[], int vertexCount);

bool readPoint(Point *point);
void savePGM(char grid[HEIGHT][WIDTH], const char *filename);

#endif