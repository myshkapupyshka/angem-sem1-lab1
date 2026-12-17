#include "geometry.h"
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

void drawLine(char grid[HEIGHT][WIDTH], Point start, Point end) {
    int deltaX = end.x - start.x;
    int deltaY = end.y - start.y;
    int stepX = 1;
    int stepY = 1;
    if (deltaX < 0) stepX = -1;
    if (deltaY < 0) stepY = -1;
    deltaX = abs(deltaX);
    deltaY = abs(deltaY);
    if (deltaY <= deltaX) {
        int pk = 2*deltaY - deltaX;
        int xk = start.x;
        int yk = start.y;
        int i;
        for(i = 0; i <= deltaX; i++) {
            Point pixel = {xk, yk};
            setPixel(grid, pixel, BORDER);
            if (pk >=0) {
                pk = pk + 2*deltaY - 2*deltaX;
                yk+=stepY;                
            }
            else pk = pk + 2*deltaY;
            xk+=stepX;
        }
    }

    else {
        int pk = 2*deltaX - deltaY;
        int xk = start.x;
        int yk = start.y;
        int i;
        for(i = 0; i <= deltaY; i++) {
            Point pixel = {xk, yk};
            setPixel(grid, pixel, BORDER);
            if (pk >=0) {
                pk = pk + 2*deltaX - 2*deltaY;
                xk+=stepX;                
            }
            else pk = pk + 2*deltaX;
            yk+=stepY;
        }
    }
}

void drawTriangle(char grid[HEIGHT][WIDTH], Point p1, Point p2, Point p3) {
    drawLine(grid, p1, p2);
    drawLine(grid, p1, p3);
    drawLine(grid, p2, p3);
}

void drawPoligon(char grid[HEIGHT][WIDTH], const Point vertices[], int vertexCount) {
    if (vertexCount < 3 || vertexCount > MAX_VERTICES) return;
    for (int i = 0; i < vertexCount; i++) {
        drawLine(grid, vertices[i], vertices[(i+1)%vertexCount]);
    }
}

void drawDDA(char grid[HEIGHT][WIDTH], Point start, Point end) {
    int deltaX = end.x - start.x;
    int deltaY = end.y - start.y;
    int N;
    if (abs(deltaX) > abs(deltaY)) N = abs(deltaX);
    else N = abs(deltaY);
    if (N == 0) {
        setPixel(grid, start, BORDER);
        return;
    }
    double stepX = deltaX / (double)N;
    double stepY = deltaY / (double)N;

    double xk = start.x;
    double yk = start.y;
    for(int i = 0; i <= N; i++) {
        Point pixel = {round(xk), round(yk)};
        setPixel(grid, pixel, BORDER);
        xk+=stepX;
        yk+=stepY;
    }
}

int countPixels(char grid[HEIGHT][WIDTH], char color) {
    int count = 0;
    for (int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            if(grid[HEIGHT - 1 - y][x] == color) count++;
        }
    }
    return count;
}

void compareAlg(char grid[HEIGHT][WIDTH], char gridDDA[HEIGHT][WIDTH], Point start, Point end) {
    clearGrid(grid);
    clearGrid(gridDDA);
    drawLine(grid, start, end);
    drawDDA(gridDDA, start, end);
    printGrid(grid);
    printGrid(gridDDA);
    int count = countPixels(grid, BORDER);
    printf("Количество пикселей в Брезенхэме: %d\n", count);
    count = countPixels(gridDDA, BORDER);
    printf("Количество пикселей в DDA: %d\n", count);
    int countDif = 0;
    int countSame = 0;
    for (int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            if (grid[y][x] != gridDDA[y][x]) countDif++;
            if(grid[y][x] == gridDDA[y][x] && grid[y][x] != EMPTY) countSame++;
        }
    }
    printf("Количество совпадающих пикселей: %d\n", countSame);
    printf("Количество различных пикселей: %d\n", countDif);
    double lenght = sqrt((start.x - end.x)*(start.x - end.x) + (start.y - end.y)*(start.y - end.y));
    printf("Длина отрезка: %lf\n", lenght);
    int deltaX = abs(start.x - end.x);
    int deltaY = abs(start.y - end.y);
    int N;
    if (deltaX > deltaY) N = deltaX;
    else N = deltaY;
    printf("Количество переходов: %d\n", N);
    printf("Количество итераций: %d\n", N+1);
}