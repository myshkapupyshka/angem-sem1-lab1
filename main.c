#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "geometry.h"
#include "test.h"


int main() {
    char grid[HEIGHT][WIDTH];
    char gridCompare[HEIGHT][WIDTH];
    clearGrid(grid);
    bool running = true;
    int input;
    while(running) {
        printf("1 - нарисовать линию (Брезенхэм) \n"
        "2 - нарисовать треугольник \n"
        "3 - заливка (рекурсия, 4х связная)\n"
        "4 - заливка (стек 4/8 связная)\n"
        "5 - очистить\n"
        "6 - пример протечки\n"
        "7 - нарисовать и закрасить многоугольник (scanline fill) \n"
        "8 - нарисовать линию (DDA) \n"
        "9 - сравнение DDA и Брезенхема \n"
        "10 - сохранить в виде файла PGM\n"
        "11 - автоматические тесты\n"
        "0 - выйти\n");
        scanf("%d", &input);
        printf("\n");
        switch(input) {
            case 1: {Point p1, p2;
                printf("Введите две точки\n");
                if(readPoint(&p1) && readPoint(&p2)) {
                    drawLine(grid, p1, p2);
                    printGrid(grid);
                }
                else printf("Некорректные координаты\n");
                printf("\n");
                break;}
            case 2: {Point p1, p2, p3;
                printf("Введите три точки\n");
                if(readPoint(&p1) && readPoint(&p2) && readPoint(&p3)) {
                    drawTriangle(grid, p1, p2, p3);
                    printGrid(grid);
                }
                else printf("Некорректные координаты\n");
                printf("\n");
                break;}
            case 3:  {Point p;
                printf("Введите точку затравки\n");
                if(readPoint(&p)) {
                    floodfill(grid, p);
                    printGrid(grid);
                }
                else printf("Некорректные координаты\n");
                printf("\n");
                break;}
            case 4:  {int connectivity;
                Point p;
                printf("Введите точку затравки\n");
                if (readPoint(&p)) {
                    printf("Введите связность: \n");
                    scanf("%d", &connectivity);
                    floodfillStack(grid, p, connectivity);
                    printGrid(grid);
                }
                else printf("Некорректные координаты\n");
                printf("\n");
                break;}
            case 5: clearGrid(grid);
                    break;
            case 6: {Point p1 = {10, 2};
                Point p2 = {17, 9};
                Point p3 = {3, 9};
                Point p4 = {10, 6};
                drawTriangle(grid, p1, p2, p3);
                floodfillStack(grid, p4, 8);
                printGrid(grid);
                printf("\n");
                break;}
            case 7: {
                int vertexCount = 0;
                Point vertices[MAX_VERTICES];
                printf("Введите количество вершин \n");
                scanf("%d", &vertexCount);
                printf("Введите вершины\n");
                bool valid = true;
                for (int i = 0; i < vertexCount; i++) {
                    if (!readPoint(&vertices[i])) {
                        valid = false;
                        break;
                    }
                }
                if (valid) {
                drawPoligon(grid, vertices, vertexCount);
                scanlineFill(grid, vertices, vertexCount);
                printGrid(grid);
                }
                else printf("Некорректные координаты\n");
                printf("\n");
                break;
            }
            case 8: {Point p1, p2;
                printf("Введите две точки\n");
                if(readPoint(&p1) && readPoint(&p2)) {
                    drawDDA(grid, p1, p2);
                    printGrid(grid);
                }
                else printf("Некорректные координаты\n");
                printf("\n");
                break;}
            case 9:{Point p1, p2;
                printf("Введите две точки\n");
                if(readPoint(&p1) && readPoint(&p2)) compareAlg(grid, gridCompare, p1, p2);
                else printf("Некорректные координаты\n");
                printf("\n");
                break;}
            case 10: savePGM(grid, "image.pgm");
                break;
            case 11: runTests();
                break;
            case 0: running = false;
                break;
        }
    }
    return 0;
}
