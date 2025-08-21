#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 10
#define MAX_COLS 10

typedef struct {
    int row;
    int col;
} Point;

typedef struct {
    Point queue[MAX_ROWS * MAX_COLS];
    int front;
    int rear;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->front = -1;
    queue->rear = -1;
    return queue;
}

void enqueue(Queue* queue, Point p) {
    if (queue->rear == MAX_ROWS * MAX_COLS - 1) {
        printf("Queue is full.\n");
        return;
    }
    if (queue->front == -1)
        queue->front = 0;
    queue->rear++;
    queue->queue[queue->rear] = p;
}

Point dequeue(Queue* queue) {
    Point p;
    if (queue->front == -1) {
        p.row = -1;
        p.col = -1;
        return p;
    }
    p = queue->queue[queue->front];
    queue->front++;
    if (queue->front > queue->rear)
        queue->front = queue->rear = -1;
    return p;
}

bool isValid(int maze[MAX_ROWS][MAX_COLS], int visited[MAX_ROWS][MAX_COLS], int row, int col) {
    return (row >= 0 && row < MAX_ROWS && col >= 0 && col < MAX_COLS && maze[row][col] && !visited[row][col]);
}

void printPath(Point path[MAX_ROWS][MAX_COLS], Point end) {
    if (path[end.row][end.col].row == -1 && path[end.row][end.col].col == -1) {
        printf("No path found.\n");
        return;
    }

    Point stack[MAX_ROWS * MAX_COLS];
    int top = -1;
    Point current = end;
    while (path[current.row][current.col].row != -1 || path[current.row][current.col].col != -1) {
        stack[++top] = current;
        current = path[current.row][current.col];
    }

    printf("Path found:\n");
    while (top >= 0) {
        printf("(%d, %d) ", stack[top].row, stack[top].col);
        top--;
    }
    printf("\n");
}

void solveMaze(int maze[MAX_ROWS][MAX_COLS], int startRow, int startCol, int endRow, int endCol) {
    int visited[MAX_ROWS][MAX_COLS];
    Point path[MAX_ROWS][MAX_COLS];

    memset(visited, 0, sizeof(visited));
    memset(path, -1, sizeof(path));

    Queue* queue = createQueue();
    Point start = {startRow, startCol};
    enqueue(queue, start);
    visited[startRow][startCol] = 1;

    int directions[4][2] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};

    while (queue->front != -1) {
        Point current = dequeue(queue);
        if (current.row == endRow && current.col == endCol) {
            printPath(path, current);
            free(queue);
            return;
        }

        for (int i = 0; i < 4; i++) {
            int newRow = current.row + directions[i][0];
            int newCol = current.col + directions[i][1];

            if (isValid(maze, visited, newRow, newCol)) {
                enqueue(queue, (Point){newRow, newCol});
                visited[newRow][newCol] = 1;
                path[newRow][newCol] = current;
            }
        }
    }

    printPath(path, (Point){-1, -1});

    free(queue);
}

int main() {
    int maze[MAX_ROWS][MAX_COLS];
    int rows, cols;
    int startRow, startCol, endRow, endCol;

    printf("Enter the number of rows and columns in the maze (max %d x %d): ", MAX_ROWS, MAX_COLS);
    scanf("%d %d", &rows, &cols);

    printf("Enter the maze (0 for blocked, 1 for open):\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &maze[i][j]);
        }
    }

    printf("Enter the starting point (row and column): ");
    scanf("%d %d", &startRow, &startCol);

    printf("Enter the ending point (row and column): ");
    scanf("%d %d", &endRow, &endCol);

    solveMaze(maze, startRow, startCol, endRow, endCol);

    return 0;
}




               //  MD ABU HOSSAIN MOHALDER
              //   DEPT. OF CSE
              //   UNIVERSITY OF BARISHAL


