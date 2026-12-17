#include "geometry.h"
#include <math.h>

static const Point directions[8] = {
    {-1, 0}, {1, 0},
    {0, -1}, {0, 1},
    {-1, -1}, {-1, 1},
    {1, -1}, {1, 1}
};

void floodfill (char grid[HEIGHT][WIDTH], Point point) {
    if ((isValidPixel(point)) && grid[HEIGHT - 1 - point.y][point.x] == EMPTY) {
        setPixel(grid, point, COLOR);
        floodfill(grid, (Point){point.x - 1, point.y});
        floodfill(grid, (Point){point.x + 1, point.y});
        floodfill(grid, (Point){point.x, point.y - 1});
        floodfill(grid, (Point){point.x, point.y + 1});
    }
}

static void push(Point stack[WIDTH * HEIGHT], int *top, Point point) {
    stack[*top] = point;
    (*top)++;
}

static Point pop(Point stack[WIDTH * HEIGHT], int *top) {
    (*top)--;
    return stack[*top];
}

static bool isEmpty(int top) {
    return top == 0;
}


void floodfillStack (char grid[HEIGHT][WIDTH], Point point, int connectivity) {
    if (connectivity != 4 && connectivity != 8) return;
    Point stack[WIDTH * HEIGHT];
    int top = 0;
    if ((isValidPixel(point)) && grid[HEIGHT - 1 - point.y][point.x] == EMPTY) {
        setPixel(grid, point, COLOR);
        push(stack, &top, point);
    }

    while (!isEmpty(top)) {
        Point topPoint = pop(stack, &top);
        Point nearPoint;
        for(int i = 0; i < connectivity; i++) {
            nearPoint.x = topPoint.x + directions[i].x;
            nearPoint.y = topPoint.y + directions[i].y;
            if (isValidPixel(nearPoint) && grid[HEIGHT - 1 - nearPoint.y][nearPoint.x] == EMPTY) {
                setPixel(grid, nearPoint, COLOR);
                push(stack, &top, nearPoint);
            }
        }
    }

}

static bool findIntersection(Point p1, Point p2, int y, double *x) {
    int minY, maxY;
    if (p1.y == p2.y) {
        return false;
    }

    if (p1.y <= p2.y) {
        minY = p1.y;
        maxY = p2.y;
    }
    else {
        minY = p2.y;
        maxY = p1.y;
    }
    if (((minY <= y) && (y < maxY))) {
        *x = p1.x + ((y - p1.y)*(p2.x - p1.x) / (double)(p2.y - p1.y));
        return true;
    }
    return false;
}

static void sortIntersections(double intersections[], int count) {
    double temp;
    for (int j = 0; j < count; j++) {
        for(int i = 0; i < count - 1 - j; i++) {
            if (intersections[i] > intersections[i+1]) {
                temp = intersections[i];
                intersections[i] = intersections[i+1];
                intersections[i+1] = temp;
            }
        }
    }
}

void scanlineFill(char grid[HEIGHT][WIDTH], const Point vertices[], int vertexCount) {
    if (vertexCount < 3 || vertexCount > MAX_VERTICES) return;
    double intersections[MAX_VERTICES];
    for (int y = 0; y < HEIGHT; y++) {
        int count = 0;
        for (int i = 0; i < vertexCount; i++) {
            if (findIntersection(vertices[i], vertices[(i+1) % vertexCount], y, &intersections[count])) count++;

        }
        sortIntersections(intersections, count);

        for (int i = 0; i+1 < count; i+=2) {
            double startX = intersections[i];
            double endX = intersections[i+1];
            for(int x = ceil(startX); x <= floor(endX); x++) {
                Point point = {x, y};
                if (isValidPixel(point) && grid[HEIGHT - 1 - point.y][point.x] == EMPTY) setPixel(grid, point, COLOR);
            }
        }
    }
}