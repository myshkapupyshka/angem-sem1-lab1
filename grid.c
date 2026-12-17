#include "geometry.h"
#include <stdio.h>

bool isValidPixel(Point point) {
    return (point.x >= 0 && point.x < WIDTH && point.y >= 0 && point.y < HEIGHT);
}

void setPixel(char grid[HEIGHT][WIDTH], Point p, char color) {
    if (isValidPixel(p)) grid[HEIGHT - 1 - p.y][p.x] = color;

}


void clearGrid(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = EMPTY;
        }
    }
}

void printGrid(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c ", grid[y][x]);
        }
        printf("\n");
    }
}