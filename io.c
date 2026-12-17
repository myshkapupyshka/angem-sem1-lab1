#include "geometry.h"
#include <stdio.h>

void savePGM(char grid[HEIGHT][WIDTH], const char *filename) {
    FILE *file = fopen(filename, "w");
    int intensity;
    if (file == NULL) return;
    fprintf(file, "P2\n%d %d\n255\n", WIDTH, HEIGHT);
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            if(grid[y][x] == '.') intensity = 255;
            if(grid[y][x] == '#') intensity = 0;
            if(grid[y][x] == '*') intensity = 128;
            fprintf(file, "%d ", intensity);
        }
        fprintf(file, "\n");
    }
    fclose(file);
}

bool readPoint(Point *point) {
    if (scanf("%d%d", &point->x, &point->y) != 2 || !isValidPixel(*point)) return false;
    return true;
}