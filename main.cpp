#include <iostream>
#include <raylib.h>
#include <deque>
#include <raymath.h>
using namespace std;

//COLORS
Color COLOR_GREEN = {173, 204, 96, 255};
Color COLOR_DARK_GREEN = {43, 51, 24, 255};

int cellSize = 30;
int cellCount = 25;
int score = 0;
bool gameOver = false;
double lastUpdateTime = 0;

// --------------------------------------------------------------------

bool elementInDeque(Vector2 element, deque<Vector2> deque, bool head)
{
    unsigned int i;
    if(head)
        i = 0;

    else
        i = 1;

    for(; i < deque.size(); i++)
    {
        if(Vector2Equals(element, deque[i]))
        {
            return true;
        }
    }

    return false;
}

bool eventTriggered(double interval)
{
    double currentTime = GetTime();

    if (currentTime - lastUpdateTime >= interval)
    {
        lastUpdateTime += interval;
        return true;
    }

    return false;
}

class Snake
{
public:

    deque <Vector2> body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
    Vector2 direction = {1, 0};
    bool addSegment = false;

    void Draw()
    {
        for(unsigned int i = 0; i < body.size(); i++)
        {
            float x = body[i].x;
            float y = body[i].y;
            Rectangle recSegment = Rectangle{x * cellSize, y * cellSize, (float)cellSize, (float)cellSize};

            DrawRectangleRounded(recSegment, 0.5, 6, COLOR_DARK_GREEN);
        }
    }

    void Update()
    {
        body.push_front(Vector2Add(body[0], direction));
        
        if(addSegment == true)
        {
            addSegment = false;
        }

        else
        {
            body.pop_back();
        }
    }

    void Reset()
    {
        body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
        direction = {1, 0};
    }
};

class Food
{
public:

    Vector2 position;
    Texture2D texture;

    Food(deque<Vector2> snakeBody)
    {
        position = GenerateRandomPos(snakeBody);
        
        Image image = LoadImage("Graphics/food.png");
        texture = LoadTextureFromImage(image);
        UnloadImage(image);
    }

    ~Food()
    {
        UnloadTexture(texture);
    }

    void Draw()
    {
        DrawTexture(texture, position.x * cellSize, position.y * cellSize, RED);
    }

    Vector2 GenerateRandomCell()
    {
        float x = GetRandomValue(0, cellCount - 1);
        float y = GetRandomValue(0, cellCount - 1);
        return Vector2{x, y};   
    }

    Vector2 GenerateRandomPos(deque<Vector2> snakeBody)
    {
        Vector2 position = GenerateRandomCell();
        while(elementInDeque(position, snakeBody, true))
        {
            position = GenerateRandomCell();
        }
        return position;
    }
};

class Game
{
public:

    Snake snake = Snake();
    Food food = Food(snake.body);

    void Draw()
    {
        snake.Draw();
        food.Draw();
    }

    void Update()
    {
        if(gameOver == false)
        {
            snake.Update();
    
            CheckCollisionWithFood();
            CheckCollisionWithBoundary();
            CheckCollisionOfHead();
        }
    }

    void CheckCollisionWithFood()
    {
        if(Vector2Equals(snake.body[0], food.position))
        {
            score++;
            food.position = food.GenerateRandomPos(snake.body);
            snake.addSegment = true;            
        }
    }

    void CheckCollisionWithBoundary()
    {
        if(snake.body[0].x == cellCount || snake.body[0].x == -1)
            GameOver();

        if(snake.body[0].y == cellCount || snake.body[0].y == -1)
            GameOver();
    }

    void CheckCollisionOfHead()
    {
        if(elementInDeque(snake.body[0], snake.body, false))
            GameOver();
    }

    void GameOver()
    {
        gameOver = true;
        score = 0;

        snake.Reset();
        food.position = food.GenerateRandomPos(snake.body);
    }
};

int main () 
{
    InitWindow(cellSize * cellCount, cellSize * cellCount, "SNAKE GAME");
    SetTargetFPS(60);

    Game game = Game();

    while(!WindowShouldClose())
    {
        BeginDrawing();

        if(eventTriggered(0.15))
            game.Update();

        if(IsKeyPressed(KEY_W) && game.snake.direction.y != 1)
            game.snake.direction = {0, -1};
        
        if(IsKeyPressed(KEY_S) && game.snake.direction.y != -1)
            game.snake.direction = {0, 1};

        if(IsKeyPressed(KEY_A) && game.snake.direction.x != 1)
            game.snake.direction = {-1, 0};

        if(IsKeyPressed(KEY_D) && game.snake.direction.x != -1)
            game.snake.direction = {1, 0 };

        if(gameOver)
        {
            DrawText("Press R to Reset", 50, 50, 40, BLACK);
            
            if(IsKeyPressed(KEY_R))
                gameOver = false;
        }

        ClearBackground(COLOR_GREEN);  
        game.Draw();

        Rectangle rec = Rectangle{0, 0, 750, 750};
        DrawRectangleLinesEx(rec, 5, BLACK);
        DrawText(TextFormat("%i", score), 680, 15, 60, BLACK);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}