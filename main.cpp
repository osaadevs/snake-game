#include <iostream>
#include <raylib.h>
#include <deque>
#include <raymath.h>

using namespace std;

Color green = {173, 204, 96, 255};
Color darkGreen = {43, 51, 24, 255};

// define grid
int cellSize = 30;
int cellCount = 20;
int offset = 75;

bool isStartScreen = true;
bool isGameOver = false;

bool isSelectingDifficulty = false;
float gameSpeed = 0.2; // Default is Medium

double lastUpdateTime = 0; // For controlling the update rate of the snake

// Function to check if an element is in a deque
bool elementInDeque(Vector2 element, deque<Vector2> deque)
{
    for (unsigned int i = 0; i < deque.size(); i++)
    {
        if (Vector2Equals(deque[i], element))
        {
            return true;
        }
    }
    return false;
}

// Function to check if a certain time interval has passed
bool eventTriggered(double interval)
{
    double currentTime = GetTime();
    if (currentTime - lastUpdateTime >= interval)
    {
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

class Snake
{
public:
    deque<Vector2> body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}}; // Using deque for efficient push and pop operations
    Vector2 direction = {1, 0};                                          // Initial direction to the right
    bool addSegment = false;                                             // Flag to indicate if a new segment should be added

    void Draw()
    {
        for (unsigned i = 0; i < body.size(); i++)
        {
            float x = body[i].x * cellSize;
            float y = body[i].y * cellSize;
            Rectangle rect = Rectangle{offset + x, offset + y, (float)cellSize, (float)cellSize};
            DrawRectangleRounded(rect, 0.5, 6, darkGreen);
        }
    }
    void Update()
    {
        body.push_front(Vector2Add(body[0], direction)); // Add a new segment in the current direction
        if (addSegment == true)
        {
            addSegment = false; // Reset the flag
        }
        else
        {
            body.pop_back(); // Remove the last segment if not adding a new one
        }
    }
    void Reset()
    {
        body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}}; // Reset the snake to its initial position
        direction = {1, 0};                                   // Reset the direction to the right
        addSegment = false;                                   // Reset the flag
    }
};

class Food
{
public:
    Vector2 position;
    Texture2D texture;

    Food(deque<Vector2> snakeBody)
    {
        Image image = LoadImage("Assets/food.png");
        texture = LoadTextureFromImage(image);
        UnloadImage(image);                           // Unload image from RAM, texture is now in VRAM
        position = GenerateRandomPosition(snakeBody); // Generate initial position for the food
    }
    ~Food()
    {
        UnloadTexture(texture); // Unload texture from VRAM
    }

    void Draw()
    {
        DrawTexture(texture, offset + position.x * cellSize, offset + position.y * cellSize, WHITE);
    }

    // Generate a random cell position within the grid
    Vector2 GenerateRandomCell()
    {
        float x = GetRandomValue(0, cellCount - 1);
        float y = GetRandomValue(0, cellCount - 1);
        return Vector2{x, y};
    }

    // Generate a random position for the food that is not occupied by the snake
    Vector2 GenerateRandomPosition(deque<Vector2> snakeBody)
    {

        Vector2 newPosition = GenerateRandomCell();

        // Ensure the new position is not occupied by the snake
        while (elementInDeque(newPosition, snakeBody))
        {
            newPosition = GenerateRandomCell();
        }
        return newPosition;
    }
};

class Game
{
public:
    Snake snake = Snake();
    Food food = Food(snake.body);
    bool running = true;
    int score = 0;
    Sound eatSound;
    Sound wallSound;
    bool isStartScreen = true;
    bool isGameOver = false;

    Game()
    {
        InitAudioDevice();                        // Initialize audio device
        eatSound = LoadSound("Assets/eat.mp3");   // Load sound for eating food
        wallSound = LoadSound("Assets/wall.mp3"); // Load sound for hitting walls
    }
    ~Game()
    {
        UnloadSound(eatSound);  // Unload sound from RAM
        UnloadSound(wallSound); // Unload sound from RAM
        CloseAudioDevice();     // Close audio device
    }

    void Draw()
    {
        food.Draw();
        snake.Draw();
    }

    void Update()
    {
        if (running)
        {
            snake.Update();
            CheckCollisionWithFood();   // Check for collisions with food
            CheckCollisionsWithWalls(); // Check for collisions with walls
            CheckCollisionsWithTail();  // Check for collisions with the snake's own body
        }
    }

    void CheckCollisionWithFood()
    {
        // Check if the snake's head collides with the food
        if (Vector2Equals(snake.body[0], food.position))
        {
            food.position = food.GenerateRandomPosition(snake.body); // Generate a new position for the food
            snake.addSegment = true;                                 // Set the flag to add a new segment to the snake
            score++;                                                 // Increment the score
            PlaySound(eatSound);                                     // Play the eating sound
        }
    }

    void CheckCollisionsWithWalls()
    {
        // Check if the snake's head collides with the walls
        if (snake.body[0].x == -1 || snake.body[0].x == cellCount ||
            snake.body[0].y == -1 || snake.body[0].y == cellCount)
        {
            gameOver();
        }
    }

    void CheckCollisionsWithTail()
    {
        // Check if the snake's head collides with its own body
        for (unsigned int i = 1; i < snake.body.size(); i++)
        {
            if (Vector2Equals(snake.body[0], snake.body[i]))
            {
                gameOver();
            }
        }
    }

    void gameOver()
    {
        snake.Reset();                                           // Reset the snake to its initial position
        food.position = food.GenerateRandomPosition(snake.body); // Reset food position
        running = false;                                         // Stop the game
        // score = 0;                                               // Reset the score
        PlaySound(wallSound); // Play the wall sound
    }
};

int main()
{
    cout << "Starting Game" << endl;
    InitWindow(2 * offset + cellSize * cellCount, 2 * offset + cellSize * cellCount, "Retro snake");
    SetTargetFPS(60);

    Game game = Game();

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(green);

        if (isStartScreen)
        {
            const char *startMessage = "Press ENTER to Start";
            const char *difficultyMessage = "Press 2 to Select Difficulty";
            int fontSize = 30;
            int screenWidth = GetScreenWidth();
            int screenHeight = GetScreenHeight();

            DrawText(startMessage, (screenWidth - MeasureText(startMessage, fontSize)) / 2, screenHeight / 2 - 50, fontSize, darkGreen);
            DrawText(difficultyMessage, (screenWidth - MeasureText(difficultyMessage, fontSize)) / 2, screenHeight / 2 + 10, fontSize, darkGreen);

            if (IsKeyPressed(KEY_ENTER))
            {
                isStartScreen = false;
                game.running = true;
            }
            else if (IsKeyPressed(KEY_TWO))
            {
                isSelectingDifficulty = true;
                isStartScreen = false;
            }
        }

        else if (isSelectingDifficulty){
            const char *difficultyTitle = "Select Difficulty";
            const char *easy = "1. Easy";
            const char *medium = "2. Medium";
            const char *hard = "3. Hard";

            int fontSize = 30;
            int screenWidth = GetScreenWidth();
            int screenHeight = GetScreenHeight();

            DrawText(difficultyTitle, (screenWidth - MeasureText(difficultyTitle, fontSize)) / 2, screenHeight / 2 - 80, fontSize, darkGreen);
            DrawText(easy, (screenWidth - MeasureText(easy, fontSize)) / 2, screenHeight / 2 - 20, fontSize, darkGreen);
            DrawText(medium, (screenWidth - MeasureText(medium, fontSize)) / 2, screenHeight / 2 + 20, fontSize, darkGreen);
            DrawText(hard, (screenWidth - MeasureText(hard, fontSize)) / 2, screenHeight / 2 + 60, fontSize, darkGreen);

            if (IsKeyPressed(KEY_ONE))
            {
                gameSpeed = 0.3; // Slower
                isSelectingDifficulty = false;
                isStartScreen = true;
            }
            else if (IsKeyPressed(KEY_TWO))
            {
                gameSpeed = 0.2; // Normal
                isSelectingDifficulty = false;
                isStartScreen = true;
            }
            else if (IsKeyPressed(KEY_THREE))
            {
                gameSpeed = 0.1; // Faster
                isSelectingDifficulty = false;
                isStartScreen = true;
            }
        }

        else if (isGameOver)
        {
            int fontSize = 30;
            const char *gameOverText = "Game Over!";
            const char *scoreText = TextFormat("Score: %d", game.score);
            const char *restartText = "Press R to Restart";
            int screenWidth = GetScreenWidth();
            int screenHeight = GetScreenHeight();
            DrawText(gameOverText, (screenWidth - MeasureText(gameOverText, fontSize)) / 2, screenHeight / 2 - 60, fontSize, darkGreen);
            DrawText(scoreText, (screenWidth - MeasureText(scoreText, fontSize)) / 2, screenHeight / 2, fontSize, darkGreen);
            DrawText(restartText, (screenWidth - MeasureText(restartText, fontSize)) / 2, screenHeight / 2 + 60, fontSize, darkGreen);

            if (IsKeyPressed(KEY_R))
            {
                game.snake.Reset();
                game.food.position = game.food.GenerateRandomPosition(game.snake.body);
                game.running = false;
                game.score = 0;
                isGameOver = false;
                isStartScreen = true;
                //gameSpeed = 0.2;
            }
        }
        else
        {
            if (eventTriggered(gameSpeed))
            {
                game.Update();
            }

            // Movement keys
            if (IsKeyPressed(KEY_UP) && game.snake.direction.y == 0)
            {
                game.snake.direction = {0, -1};
                game.running = true;
            }
            else if (IsKeyPressed(KEY_DOWN) && game.snake.direction.y == 0)
            {
                game.snake.direction = {0, 1};
                game.running = true;
            }
            else if (IsKeyPressed(KEY_LEFT) && game.snake.direction.x == 0)
            {
                game.snake.direction = {-1, 0};
                game.running = true;
            }
            else if (IsKeyPressed(KEY_RIGHT) && game.snake.direction.x == 0)
            {
                game.snake.direction = {1, 0};
                game.running = true;
            }

            // Draw game content
            DrawRectangleLinesEx(Rectangle{(float)offset - 5, (float)offset - 5, (float)cellSize * cellCount + 10, (float)cellSize * cellCount + 10}, 5, darkGreen);
            DrawText("Snake Game", offset - 5, 30, 30, darkGreen);
            DrawText(TextFormat("Score: %d", game.score), offset - 5, offset + cellSize * cellCount + 10, 20, darkGreen);
            game.Draw();

            // Game over condition trigger (if needed)
            if (!game.running)
            {
                isGameOver = true;
            }
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
