#include "geometry.h"
#include "test.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Тесты проверяют общедоступный интерфейс, не обращаясь к static-функциям. */
static void checkTest(bool condition, const char *name, int *passed, int *total) {
    (*total)++;
    if (condition) {
        (*passed)++;
        printf("Тест %d. %s: ПРОЙДЕН\n", *total, name);
    } else {
        printf("Тест %d. %s: ОШИБКА\n", *total, name);
    }
}

static bool pixelIs(char grid[HEIGHT][WIDTH], Point point, char color) {
    return isValidPixel(point) &&
           grid[HEIGHT - 1 - point.y][point.x] == color;
}

static bool gridsEqual(char first[HEIGHT][WIDTH],
                       char second[HEIGHT][WIDTH]) {
    return memcmp(first, second, WIDTH * HEIGHT * sizeof(char)) == 0;
}

/* Проверяем оба конца отрезка, число пикселей и положение
   каждого пикселя относительно математического отрезка. */
static bool checkLine(void (*draw)(char [HEIGHT][WIDTH], Point, Point),
                      Point start, Point end) {
    char grid[HEIGHT][WIDTH];
    clearGrid(grid);
    draw(grid, start, end);

    int deltaX = end.x - start.x;
    int deltaY = end.y - start.y;
    int steps = abs(deltaX) > abs(deltaY) ? abs(deltaX) : abs(deltaY);

    if (!pixelIs(grid, start, BORDER) || !pixelIs(grid, end, BORDER) ||
        countPixels(grid, BORDER) != steps + 1) {
        return false;
    }

    if (steps == 0) return true;

    /* На каждом значении ведущей координаты ровно один пиксель,
       отклонение другой координаты от прямой не больше 0.5. */
    for (int i = 0; i <= steps; i++) {
        double x = start.x + deltaX * (double)i / steps;
        double y = start.y + deltaY * (double)i / steps;
        int found = 0;

        if (abs(deltaX) >= abs(deltaY)) {
            int column = (int)round(x);
            for (int row = 0; row < HEIGHT; row++) {
                if (pixelIs(grid, (Point){column, row}, BORDER)) {
                    if (fabs(row - y) > 0.500001) return false;
                    found++;
                }
            }
        } else {
            int row = (int)round(y);
            for (int column = 0; column < WIDTH; column++) {
                if (pixelIs(grid, (Point){column, row}, BORDER)) {
                    if (fabs(column - x) > 0.500001) return false;
                    found++;
                }
            }
        }
        if (found != 1) return false;
    }
    return true;
}

int runTests(void) {
    int passed = 0;
    int total = 0;
    char grid[HEIGHT][WIDTH];
    char second[HEIGHT][WIDTH];

    puts("\n===== АВТОМАТИЧЕСКИЕ ТЕСТЫ =====");

    /* Работа с растровой сеткой. */
    clearGrid(grid);
    checkTest(countPixels(grid, EMPTY) == WIDTH * HEIGHT,
              "Очистка сетки", &passed, &total);
    checkTest(isValidPixel((Point){0, 0}) &&
              isValidPixel((Point){WIDTH - 1, HEIGHT - 1}) &&
              !isValidPixel((Point){-1, 0}) &&
              !isValidPixel((Point){WIDTH, 0}) &&
              !isValidPixel((Point){0, -1}) &&
              !isValidPixel((Point){0, HEIGHT}),
              "Проверка границ координат", &passed, &total);
    setPixel(grid, (Point){2, 3}, BORDER);
    setPixel(grid, (Point){-1, 3}, COLOR);
    checkTest(grid[HEIGHT - 1 - 3][2] == BORDER &&
              countPixels(grid, BORDER) == 1 &&
              countPixels(grid, COLOR) == 0,
              "Запись пикселя и игнорирование точки вне сетки",
              &passed, &total);

    /* Растеризация: все восемь октантов. */
        const Point start = {15, 10};
    const Point offsets[8] = {
        {5, 2}, {2, 5}, {-2, 5}, {-5, 2},
        {-5, -2}, {-2, -5}, {2, -5}, {5, -2}
    };
    bool bresenhamOK = true;
    bool ddaOK = true;
    for (int i = 0; i < 8; i++) {
        Point end = {start.x + offsets[i].x, start.y + offsets[i].y};
        if (!checkLine(drawLine, start, end)) bresenhamOK = false;
        if (!checkLine(drawDDA, start, end)) ddaOK = false;
    }
    checkTest(bresenhamOK, "Брезенхэм: все восемь октантов",
              &passed, &total);
    checkTest(ddaOK, "DDA: все восемь октантов", &passed, &total);

    checkTest(checkLine(drawLine, (Point){9, 3}, (Point){2, 3}) &&
              checkLine(drawLine, (Point){2, 3}, (Point){9, 3}),
              "Брезенхэм: горизонтальные отрезки в обе стороны",
              &passed, &total);
    checkTest(checkLine(drawLine, (Point){3, 8}, (Point){3, 1}) &&
              checkLine(drawLine, (Point){3, 1}, (Point){3, 8}),
              "Брезенхэм: вертикальные отрезки в обе стороны",
              &passed, &total);
    checkTest(checkLine(drawLine, (Point){4, 4}, (Point){4, 4}),
              "Брезенхэм: отрезок нулевой длины", &passed, &total);
    checkTest(checkLine(drawDDA, (Point){9, 3}, (Point){2, 3}) &&
              checkLine(drawDDA, (Point){2, 3}, (Point){9, 3}) &&
              checkLine(drawDDA, (Point){3, 8}, (Point){3, 1}) &&
              checkLine(drawDDA, (Point){3, 1}, (Point){3, 8}),
              "DDA: горизонтальные и вертикальные отрезки",
              &passed, &total);
        checkTest(checkLine(drawDDA, (Point){4, 4}, (Point){4, 4}),
              "DDA: отрезок нулевой длины", &passed, &total);

    /* Пример, где правила округления дают разные пиксели. */
    clearGrid(grid);
    clearGrid(second);
    drawLine(grid, (Point){0, 2}, (Point){4, 0});
    drawDDA(second, (Point){0, 2}, (Point){4, 0});
    int same = 0, different = 0;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] == BORDER && second[y][x] == BORDER) same++;
            if (grid[y][x] != second[y][x]) different++;
        }
    }
    checkTest(same == 3 && different == 4 &&
              countPixels(grid, BORDER) == 5 &&
              countPixels(second, BORDER) == 5,
              "Сравнение DDA и Брезенхэма: известное расхождение",
              &passed, &total);

    /* Построение контуров и заливка. */
    const Point square[] = {{2, 2}, {6, 2}, {6, 6}, {2, 6}};
    const Point seed = {4, 4};

    clearGrid(grid);
    drawTriangle(grid, (Point){2, 2}, (Point){6, 2}, (Point){4, 4});
    checkTest(countPixels(grid, BORDER) == 8 &&
              pixelIs(grid, (Point){3, 3}, BORDER) &&
              pixelIs(grid, (Point){5, 3}, BORDER) &&
              pixelIs(grid, (Point){4, 4}, BORDER),
              "Построение треугольника", &passed, &total);
        clearGrid(grid);
    drawPoligon(grid, square, 4);
    checkTest(countPixels(grid, BORDER) == 16 &&
              pixelIs(grid, (Point){2, 4}, BORDER),
              "Замыкание контура квадрата", &passed, &total);

    floodfill(grid, seed);
    checkTest(countPixels(grid, COLOR) == 9 &&
              countPixels(grid, BORDER) == 16 &&
              pixelIs(grid, (Point){1, 1}, EMPTY),
              "Рекурсивная заливка квадрата", &passed, &total);

    clearGrid(second);
    drawPoligon(second, square, 4);
    floodfillStack(second, seed, 4);
    checkTest(countPixels(second, COLOR) == 9 && gridsEqual(grid, second),
              "Совпадение рекурсивной и стековой 4-связной заливки",
              &passed, &total);

    clearGrid(second);
    drawPoligon(second, square, 4);
    floodfillStack(second, seed, 8);
    checkTest(countPixels(second, COLOR) == 9 && gridsEqual(grid, second),
              "8-связная заливка без протечки через квадрат",
              &passed, &total);

    clearGrid(second);
    drawPoligon(second, square, 4);
    floodfill(second, (Point){2, 2});
    floodfill(second, (Point){-1, 0});
    floodfillStack(second, (Point){2, 2}, 4);
    floodfillStack(second, (Point){WIDTH, 0}, 8);
    checkTest(countPixels(second, COLOR) == 0 &&
              countPixels(second, BORDER) == 16,
              "Затравка на границе или вне сетки", &passed, &total);
        floodfillStack(second, seed, 5);
    checkTest(countPixels(second, COLOR) == 0,
              "Недопустимое значение связности", &passed, &total);

    scanlineFill(second, square, 4);
    checkTest(countPixels(second, COLOR) == 9 &&
              countPixels(second, BORDER) == 16 && gridsEqual(grid, second),
              "Scanline: квадрат и сравнение с Flood Fill",
              &passed, &total);

    const Point concave[] = {
        {1, 1}, {9, 1}, {9, 8}, {7, 8},
        {7, 3}, {3, 3}, {3, 8}, {1, 8}
    };
    clearGrid(grid);
    drawPoligon(grid, concave, 8);
    scanlineFill(grid, concave, 8);
    checkTest(countPixels(grid, COLOR) == 17 &&
              pixelIs(grid, (Point){2, 5}, COLOR) &&
              pixelIs(grid, (Point){8, 5}, COLOR) &&
              pixelIs(grid, (Point){5, 5}, EMPTY),
              "Scanline: невыпуклый многоугольник", &passed, &total);

    clearGrid(grid);
    drawPoligon(grid, square, 2);
    scanlineFill(grid, square, MAX_VERTICES + 1);
    checkTest(countPixels(grid, EMPTY) == WIDTH * HEIGHT,
              "Недопустимое количество вершин", &passed, &total);

        /* Диагональный контур: 4-связность удерживает заливку внутри,
       8-связность позволяет ей пройти между соседями по диагонали. */
    const Point diamond[] = {{10, 2}, {17, 9}, {10, 16}, {3, 9}};
    clearGrid(grid);
    clearGrid(second);
    drawPoligon(grid, diamond, 4);
    drawPoligon(second, diamond, 4);
    floodfillStack(grid, (Point){10, 9}, 4);
    floodfillStack(second, (Point){10, 9}, 8);
    checkTest(countPixels(grid, COLOR) == 85 &&
              pixelIs(grid, (Point){0, 0}, EMPTY),
              "4-связная заливка диагонального контура",
              &passed, &total);
    checkTest(countPixels(second, COLOR) == WIDTH * HEIGHT - 28 &&
              pixelIs(second, (Point){0, 0}, COLOR) &&
              countPixels(second, BORDER) == 28,
              "Протечка при 8-связной заливке", &passed, &total);


    printf("\nИтог: %d из %d тестов пройдено.\n\n", passed, total);
    return total - passed;
}

/* Отдельный исполняемый файл для команды make test.
   При обычной сборке main находится только в main.c. */
#ifdef TEST_STANDALONE
int main(void) {
    return runTests() == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
#endif

