
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <iostream>
#include <vector>
#include <random>
#include <string>





// GAME SETTINGS

const int ROWS = 16;
const int COLS = 16;
const int TILE_SIZE = 32;
const int MINE_COUNT = 40;

const int WINDOW_WIDTH = COLS * TILE_SIZE;
const int WINDOW_HEIGHT = ROWS * TILE_SIZE;





// CELL STRUCTURE

struct Cell
{
    bool isMine = false;
    bool isRevealed = false;
    bool isFlagged = false;

    int neighborMines = 0;
};






// GAME VARIABLES

std::vector<std::vector<Cell>> board(
    ROWS, std::vector<Cell>(COLS)
);

enum class GameState
{
    Playing,
    GameOver,
    Won
};

GameState state = GameState::Playing;





// NUMBER COLORS

SDL_Color getNumberColor(int number)
{
    switch (number)
    {
    case 1: return { 0, 0, 255, 255 };       // Blue
    case 2: return { 0, 128, 0, 255 };       // Green
    case 3: return { 255, 0, 0, 255 };      // Red
    case 4: return { 0, 0, 128, 255 };      // Dark blue
    case 5: return { 128, 0, 0, 255 };      // Dark red
    case 6: return { 0, 128, 128, 255 };    // Cyan
    case 7: return { 0, 0, 0, 255 };        // Black
    case 8: return { 128, 128, 128, 255 };  // Gray

    default: return { 0, 0, 0, 255 };
    }
}





// RENDER TEXT

void renderText(
    SDL_Renderer* renderer,
    TTF_Font* font,
    const std::string& text,
    float x,
    float y,
    SDL_Color color
)
{
    SDL_Surface* surface = TTF_RenderText_Blended(
        font,
        text.c_str(),
        text.size(),
        color
    );

    if (surface == nullptr)
    {
        std::cerr << "Text rendering failed: "
            << SDL_GetError() << '\n';
        return;
    }

    SDL_Texture* texture =
        SDL_CreateTextureFromSurface(renderer, surface);

    if (texture != nullptr)
    {
        SDL_FRect destination;

        destination.w = static_cast<float>(surface->w);
        destination.h = static_cast<float>(surface->h);

        destination.x = x - destination.w / 2.0f;
        destination.y = y - destination.h / 2.0f;

        SDL_RenderTexture(
            renderer,
            texture,
            nullptr,
            &destination
        );

        SDL_DestroyTexture(texture);
    }

    SDL_DestroySurface(surface);
}




// PLACE MINES

void placeMines()
{
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<> rowDist(0, ROWS - 1);
    std::uniform_int_distribution<> colDist(0, COLS - 1);

    int placed = 0;

    while (placed < MINE_COUNT)
    {
        int r = rowDist(gen);
        int c = colDist(gen);

        if (!board[r][c].isMine)
        {
            board[r][c].isMine = true;
            placed++;
        }
    }
}




// CALCULATE NEIGHBORING MINES

void calculateNeighbors()
{
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            if (board[r][c].isMine)
                continue;

            int count = 0;

            for (int dr = -1; dr <= 1; dr++)
            {
                for (int dc = -1; dc <= 1; dc++)
                {
                    int nr = r + dr;
                    int nc = c + dc;

                    if (nr >= 0 && nr < ROWS &&
                        nc >= 0 && nc < COLS &&
                        board[nr][nc].isMine)
                    {
                        count++;
                    }
                }
            }

            board[r][c].neighborMines = count;
        }
    }
}




// REVEAL CELL

void revealCell(int r, int c)
{
    // Check boundaries
    if (r < 0 || r >= ROWS ||
        c < 0 || c >= COLS)
        return;

    Cell& cell = board[r][c];

    // Ignore revealed or flagged cells
    if (cell.isRevealed || cell.isFlagged)
        return;

    cell.isRevealed = true;

    // Check for mine
    if (cell.isMine)
    {
        state = GameState::GameOver;
        return;
    }

    // Flood fill
    if (cell.neighborMines == 0)
    {
        for (int dr = -1; dr <= 1; dr++)
        {
            for (int dc = -1; dc <= 1; dc++)
            {
                revealCell(r + dr, c + dc);
            }
        }
    }
}





// TOGGLE FLAG

void toggleFlag(int r, int c)
{
    if (r < 0 || r >= ROWS ||
        c < 0 || c >= COLS)
        return;

    Cell& cell = board[r][c];

    if (!cell.isRevealed)
    {
        cell.isFlagged = !cell.isFlagged;
    }
}




// CHECK WIN CONDITION

void checkWin()
{
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            if (!board[r][c].isMine &&
                !board[r][c].isRevealed)
            {
                return;
            }
        }
    }

    state = GameState::Won;
}




// DRAW BOARD

void drawBoard(
    SDL_Renderer* renderer,
    TTF_Font* font
)
{
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            Cell& cell = board[r][c];

            SDL_FRect rect;

            rect.x = static_cast<float>(c * TILE_SIZE);
            rect.y = static_cast<float>(r * TILE_SIZE);
            rect.w = TILE_SIZE - 1;
            rect.h = TILE_SIZE - 1;

            // Determine tile background
            if (cell.isRevealed)
            {
                SDL_SetRenderDrawColor(
                    renderer, 200, 200, 200, 255
                );
            }
            else
            {
                SDL_SetRenderDrawColor(
                    renderer, 100, 100, 100, 255
                );
            }

            // Show all mines after losing
            if (state == GameState::GameOver &&
                cell.isMine)
            {
                SDL_SetRenderDrawColor(
                    renderer, 255, 100, 100, 255
                );
            }

            SDL_RenderFillRect(renderer, &rect);

            float centerX = rect.x + TILE_SIZE / 2.0f;
            float centerY = rect.y + TILE_SIZE / 2.0f;

            // Draw flags
            if (cell.isFlagged && !cell.isRevealed)
            {
                SDL_Color flagColor = {
                    255, 0, 0, 255
                };

                renderText(
                    renderer,
                    font,
                    "F",
                    centerX,
                    centerY,
                    flagColor
                );
            }

            // Draw mines
            if (cell.isMine &&
                (cell.isRevealed ||
                    state == GameState::GameOver))
            {
                SDL_Color mineColor = {
                    0, 0, 0, 255
                };

                renderText(
                    renderer,
                    font,
                    "*",
                    centerX,
                    centerY,
                    mineColor
                );
            }

            // Draw neighboring mine numbers
            if (cell.isRevealed &&
                !cell.isMine &&
                cell.neighborMines > 0)
            {
                SDL_Color color =
                    getNumberColor(cell.neighborMines);

                renderText(
                    renderer,
                    font,
                    std::to_string(cell.neighborMines),
                    centerX,
                    centerY,
                    color
                );
            }
        }
    }
}


int main(int argc, char* argv[])
{
    // Initialize SDL
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cerr << "SDL initialization failed: "
            << SDL_GetError() << '\n';

        return 1;
    }

    // Initialize SDL_ttf
    if (!TTF_Init())
    {
        std::cerr << "TTF initialization failed: "
            << SDL_GetError() << '\n';

        SDL_Quit();
        return 1;
    }

    // Create window
    SDL_Window* window = SDL_CreateWindow(
        "Minesweeper",
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        0
    );

    if (window == nullptr)
    {
        std::cerr << "Window creation failed: "
            << SDL_GetError() << '\n';

        TTF_Quit();
        SDL_Quit();

        return 1;
    }

    // Create renderer
    SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        nullptr
    );

    if (renderer == nullptr)
    {
        std::cerr << "Renderer creation failed: "
            << SDL_GetError() << '\n';

        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();

        return 1;
    }

    // Load Fixedsys font
    TTF_Font* font = TTF_OpenFont(
        "C:/Windows/Fonts/arial.ttf",
        24
    );

    if (font == nullptr)
    {
        std::cerr << "Font loading failed: "
            << SDL_GetError() << '\n';

        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();

        return 1;
    }

    // Initialize game board
    placeMines();
    calculateNeighbors();

    bool running = true;
    SDL_Event event;




    // GAME LOOP

    while (running)
    {
        // Handle events
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                running = false;
            }

            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
                state == GameState::Playing)
            {
                int mouseX =
                    static_cast<int>(event.button.x);

                int mouseY =
                    static_cast<int>(event.button.y);

                int col = mouseX / TILE_SIZE;
                int row = mouseY / TILE_SIZE;

                if (row >= 0 && row < ROWS &&
                    col >= 0 && col < COLS)
                {
                    if (event.button.button == SDL_BUTTON_LEFT)
                    {
                        revealCell(row, col);

                        if (state == GameState::Playing)
                            checkWin();
                    }

                    else if (
                        event.button.button == SDL_BUTTON_RIGHT)
                    {
                        toggleFlag(row, col);
                    }
                }
            }
        }

        // Clear screen
        SDL_SetRenderDrawColor(
            renderer, 30, 30, 30, 255
        );

        SDL_RenderClear(renderer);

        // Draw game board
        drawBoard(renderer, font);

        // Display game state
        if (state == GameState::GameOver)
        {
            SDL_Color color = {
                255, 0, 0, 255
            };

            renderText(
                renderer,
                font,
                "GAME OVER",
                WINDOW_WIDTH / 2.0f,
                WINDOW_HEIGHT / 2.0f,
                color
            );
        }
        else if (state == GameState::Won)
        {
            SDL_Color color = {
                0, 150, 0, 255
            };

            renderText(
                renderer,
                font,
                "YOU WIN!",
                WINDOW_WIDTH / 2.0f,
                WINDOW_HEIGHT / 2.0f,
                color
            );
        }

        // Present frame
        SDL_RenderPresent(renderer);
    }


    // CLEANUP

    TTF_CloseFont(font);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_Quit();
    SDL_Quit();

    return 0;
}

