#include "raylib.h"
#include <iostream>
#include <deque>
#include "raymath.h"

using namespace std;

int cellSize = 30;
int cellCount = 25;
bool gameOn = true;

double lastUpdateTime = 0;

bool ElementInDeque(Vector2 element, const deque<Vector2>& deque) {
    for (Vector2 i: deque) {
        if (Vector2Equals(i, element)) {
            return true;
        }
    }
    return false;
}


bool eventTriggered(double interval) {
    double currentTime = GetTime();
    if (currentTime - lastUpdateTime >= interval) {
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}


typedef struct Food {
    Vector2 foodPosition{};

    explicit Food(const deque<Vector2> &snakeBody) {
        foodPosition = GenerateRandomPosition(snakeBody);
    }
    void Draw() const {
        DrawRectangle(
            static_cast<int>(foodPosition.x * cellSize),
            static_cast<int>(foodPosition.y * cellSize),
            cellSize,
            cellSize,
            RED
            );
    }

    static Vector2 GenerateRandomCell() {
        int x = GetRandomValue(0, cellCount - 1);
        int y = GetRandomValue(0, cellCount - 1);
        return Vector2{
            static_cast<float>(x),
            static_cast<float>(y)
        };
    }

    static Vector2 GenerateRandomPosition(const deque<Vector2>& snakeBody) {

        Vector2 position = GenerateRandomCell();
        while (ElementInDeque(position, snakeBody)) {
            position = GenerateRandomCell();
        }

        return position;
    }
} Food;


typedef struct Snake {
    float x = GetRandomValue(0, cellCount - 1);
    float y = GetRandomValue(0, cellCount - 1);
    deque<Vector2> body = {Vector2(x, y)};

    Vector2 direction = {1,0};
    void Draw() {
        for (auto [x, y]: body) {
            DrawRectangle(
                static_cast<int>(x * cellSize),
                static_cast<int>(y * cellSize),
                cellSize,
                cellSize,
                DARKGREEN
            );        }
    }

    void Update() {
        body.pop_back();
        body.push_front(Vector2Add(body[0], direction));
    }

    void IncreaseSize() {
        body.push_front(Vector2Add(body[0], direction));
    }
} Snake;


struct Game {
    Snake snake = Snake();
    Food food = Food(snake.body);

    void Draw() {
        food.Draw();
        snake.Draw();
    }

    void Update() {
        snake.Update();
        CheckCollisionWithFood();
        CheckCollisionWithSelf();
        CheckCollisionWithWall();
    }

    void CheckCollisionWithFood() {
        if (Vector2Equals(snake.body[0], food.foodPosition)) {
            food.foodPosition = Food::GenerateRandomPosition(snake.body);
            snake.IncreaseSize();
        }
    }

    void CheckCollisionWithSelf() {
        for (int i = 1; i < snake.body.size(); i++) {
            if (Vector2Equals(snake.body[0], snake.body[i])) {
                gameOn = false;
            }
        }
    }

    void CheckCollisionWithWall() {
        if (snake.body[0].x > 24 || snake.body[0].x < 0 || snake.body[0].y < 0 || snake.body[0].y > 24) {
            gameOn = false;
        }
    }
};


int main() {
    cout << "Starting the game";
    InitWindow(cellSize*cellCount, cellSize*cellCount, "Snake game:");
    SetTargetFPS(60);

    Game game = Game();

    while (!WindowShouldClose()) {


        if (eventTriggered(0.1)) {
            game.Update();
        }

        if (gameOn) {
            if (IsKeyPressed(KEY_UP) && game.snake.direction.y != 1) {
                game.snake.direction = {0, -1};
            }
            if (IsKeyPressed(KEY_DOWN) && game.snake.direction.y != -1) {
                game.snake.direction = {0, 1};
            }
            if (IsKeyPressed(KEY_LEFT) && game.snake.direction.x != 1) {
                game.snake.direction = {-1, 0};
            }
            if (IsKeyPressed(KEY_RIGHT) && game.snake.direction.x != -1) {
                game.snake.direction = {1, 0};
            }
            BeginDrawing();
            ClearBackground(RAYWHITE);
            game.Draw();
        }else {
            DrawText("Game Over!", cellCount*cellSize/2.5, cellCount*cellSize/2.5, 30, BLACK);
        }


        EndDrawing();
    }

    CloseWindow();
    return 0;
}
