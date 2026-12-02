
#include <iostream>
#include <vector>
#include <ncurses.h>
#include <random>
#include <utility>
#include <cstdlib>
#include <chrono>

#define MAX_ROW 19
using namespace std;

random_device rd;
mt19937 gen(rd());

// I-piece
int I[4][4] = {
    {0, 0, 0, 0},
    {1, 1, 1, 1},
    {0, 0, 0, 0},
    {0, 0, 0, 0}};

// O-piece
int O[4][4] = {
    {0, 1, 1, 0},
    {0, 1, 1, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0}};

// T-piece
int T[4][4] = {
    {0, 1, 0, 0},
    {1, 1, 1, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0}};

// L-piece
int L[4][4] = {
    {0, 0, 1, 0},
    {1, 1, 1, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0}};

// J-piece
int J[4][4] = {
    {1, 0, 0, 0},
    {1, 1, 1, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0}};

// S-piece
int S[4][4] = {
    {0, 1, 1, 0},
    {1, 1, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0}};

// Z-piece
int Z[4][4] = {
    {1, 1, 0, 0},
    {0, 1, 1, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0}};

int fallingBlock[4][4] = {
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0}};

int (*tetroidArr[7])[4] = {I, O, T, L, J, S, Z};

vector<pair<int, int>> tetroidsOrigin = {
    {1, 0},
    {0, 1},
    {0, 1},
    {0, 2},
    {0, 0},
    {0, 1},
    {0, 0}};

int currentBlock;
int score = 0;
pair<int, int> blockCoordinates;
// int connectedComponents = 1;

int randomOne();
int randomSeven();
int randomSix();

void mergeBlockAndState(vector<vector<int>> &);

void printGrid(int &userRows, int &userColumns);

bool updateGrid(vector<vector<int>> &gameState);

void randomGameState(vector<vector<int>> &gameState);

void resetGameState(vector<vector<int>> &gameState);

void blockMove(vector<vector<int>> &gameState, int i, int j);

void rowCheck(vector<vector<int>> &gameState);
// void dfs(vector<vector<int>>& gameState, int r, int c, vector<vector<int>>& vis);

// int getConnectedComponents(vector<vector<int>>& gameState);

void rotateClockWise(vector<vector<int>> &gameState);
bool isOccupied(vector<vector<int>> &gameState, int stateRow, int stateCol);

int main(int argc, char const *argv[])
{
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);

    int row = 20;
    int col = 10;

    vector<vector<int>> gameState(row + 1, vector<int>(col + 2, 0));
    for (int j = 0; j < gameState[0].size(); ++j)
    {
        gameState[gameState.size() - 1][j] = 1;
    }
    for (int i = 0; i < gameState.size() - 1; ++i)
    {
        gameState[i][0] = 1;
        gameState[i][gameState[0].size() - 1] = 1;
    }
    printGrid(row, col);
    auto lastFallTime = chrono::steady_clock::now();
    while (true)
    {
        int ch = 0;
        randomGameState(gameState);
        while (updateGrid(gameState))
        {
            ch = getch();
            if (ch == 'q')
                break;
            if (ch == KEY_LEFT)
            {
                blockMove(gameState, -1, 0);
            }
            else if (ch == KEY_RIGHT)
            {
                blockMove(gameState, +1, 0);
            }
            else if (ch == KEY_DOWN)
            {
                blockMove(gameState, 0, +1);
            }
            else if (ch == KEY_UP)
            {
                rotateClockWise(gameState);
            }
            auto currentTime = chrono::steady_clock::now();

            auto elapsedTime = chrono::duration_cast<chrono::milliseconds>(currentTime - lastFallTime).count();
            if (elapsedTime >= 500)
            {
                blockCoordinates.first += 1;
                lastFallTime = currentTime;
            }
        }
        if (ch == 'q')
            break;
        mergeBlockAndState(gameState);
        rowCheck(gameState);
    }

    endwin();
    return 0;
}

int randomSix()
{
    uniform_int_distribution<int> dist(0, 6);
    return dist(gen);
}

int randomSeven()
{
    uniform_int_distribution<int> dist(1, 7);
    return dist(gen);
}

void mergeBlockAndState(vector<vector<int>> &gameState)
{
    for (int i = blockCoordinates.first; i < blockCoordinates.first + 4; ++i)
    {
        for (int j = blockCoordinates.second; j < blockCoordinates.second + 4; ++j)
        {
            if (i >= 0 && i < gameState.size() - 1 && j >= 0 && j < gameState[0].size())
            {
                gameState[i][j] = gameState[i][j] + fallingBlock[i - blockCoordinates.first][j - blockCoordinates.second];
            }
        }
    }
}

void printGrid(int &userRows, int &userColumns)
{
    for (int i = 0; i < userRows; ++i)
    {
        int j = 0;
        for (; j < userColumns * 3; j += 3)
        {
            mvprintw(i, j, "|..");
        }
        mvprintw(i, j, "|");
    }
    mvprintw(2, 35, "TTTTT EEEE TTTTT RRRR  IIIII  SSSS");
    mvprintw(3, 35, "  T   E      T   R  R    I    S  ");
    mvprintw(4, 35, "  T   EEEE   T   RRR     I    SSSS");
    mvprintw(5, 35, "  T   E      T   R R     I       S");
    mvprintw(6, 35, "  T   EEEE   T   R  R  IIIII  SSSS");

    mvprintw(10, 35, "--------------------");
    mvprintw(11, 35, "      SCORE");
    mvprintw(12, 35, "         %d",score);
    mvprintw(13, 35, "--------------------");
    mvprintw(14, 35, "Made by ruru :3");
    mvprintw(15, 35, "Press 'q' to Quit.");

refresh();
}

bool updateGrid(vector<vector<int>> &gameState)
{
    int gsRow = gameState.size();
    int gsCol = gameState[0].size();

    for (int i = 0; i < gsRow - 1; ++i)
    {
        for (int j = 1; j < gsCol - 1; ++j)
        {
            int k = 3 * j - 2;
            if (gameState[i][j] == 1)
            {
                mvprintw(i, k, "[]");
            }
            else
            {
                mvprintw(i, k, "  ");
            }
        }
    }
    for (int i = blockCoordinates.first; i < blockCoordinates.first + 4; ++i)
    {
        for (int j = blockCoordinates.second; j < blockCoordinates.second + 4; ++j)
        {
            int k = 3 * j - 2;
            if (i >= 0 && i < gsRow - 1 && j >= 0 && j < gsCol)
            {
                if (fallingBlock[i - blockCoordinates.first][j - blockCoordinates.second] == 1)
                {
                    mvprintw(i, k, "[]");
                }
                else
                {
                    mvprintw(i, k, "");
                }
            }
        }
    }
    mvprintw(12, 35, "         %d",score);
    refresh();
    for (int i = blockCoordinates.first + 1; i < blockCoordinates.first + 5; ++i)
    {
        for (int j = blockCoordinates.second; j < blockCoordinates.second + 4; ++j)
        {
            if (i >= 0 && i < gsRow && j >= 1 && j < gsCol)
            {
                if (fallingBlock[i - blockCoordinates.first - 1][j - blockCoordinates.second] == 1 && gameState[i][j] == 1)
                    return false;
            }
        }
    }
    return true;
}

void randomGameState(vector<vector<int>> &gameState)
{
    int r = randomSeven();
    blockCoordinates.first = 0;
    blockCoordinates.second = r;
    int k = randomSix();
    currentBlock = k;
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            fallingBlock[i][j] = tetroidArr[k][i][j];
        }
    }
    if (!updateGrid(gameState))
    {
        exit(0);
    }
}

void resetGameState(vector<vector<int>> &gameState)
{
    for (int i = 0; i < gameState.size(); ++i)
    {
        for (int j = 0; j < gameState[0].size(); ++j)
        {
            gameState[i][j] = 0;
        }
    }
}

// this approach failed 

// void dfs(vector<vector<int>>&gameState,int r,int c,vector<vector<int>>&vis) {
//     vis[r][c] = 1;
//     int dx[] = {-1, 1, 0, 0};
//     int dy[] = {0, 0, -1, 1};
//     for(int i = 0;i<4;++i) {
//         int nc = c+dx[i];
//         int nr = r+dy[i];
//         if(nc>=0&&nc<gameState[0].size()&&nr>=0&&nr<gameState.size()&&vis[nr][nc]==0&&isOccupied(gameState,nr,nc)) {
//             dfs(gameState,nr,nc,vis);
//         }
//     }
// }

// int getConnectedComponents(vector<vector<int>>&gameState) {
//     int gsRow = gameState.size();
//     int gsCol = gameState[0].size();
//     int count = 0;
//     vector<vector<int>>vis(gsRow,vector<int>(gsCol,0));
//     for(int i =0;i<gsRow;++i) {
//         for(int j = 0;j<gsCol;++j) {
//             if(vis[i][j]==0&&isOccupied(gameState,i,j)) {
//                 ++count;
//                 dfs(gameState,i,j,vis);
//             }
//         }
//     }
//     return count;
// }

bool isOccupied(vector<vector<int>> &gameState, int stateRow, int stateCol)
{
    if (gameState[stateRow][stateCol] == 1)
        return true;
    int nr = stateRow - blockCoordinates.first;
    int nc = stateCol - blockCoordinates.second;
    if (nr >= 0 && nr < 4 && nc >= 0 && nc < 4)
    {
        if (fallingBlock[nr][nc] == 1)
            return true;
    }
    return false;
}

void blockMove(vector<vector<int>> &gameState, int k, int j)
{
    bool isPossible = true;
    int gsRow = gameState.size();
    int gsCol = gameState[0].size();
    for (int i = blockCoordinates.first + j; i < blockCoordinates.first + 4 + j; ++i)
    {
        for (int j = blockCoordinates.second + k; j < blockCoordinates.second + 4 + k; ++j)
        {
            if (i >= 0 && i < gsRow && j >= 0 && j < gsCol)
            {
                if (fallingBlock[i - blockCoordinates.first][j - (blockCoordinates.second + k)] == 1 && gameState[i][j] == 1)
                {
                    isPossible = false;
                }
            }
        }
    }
    if (isPossible)
    {
        blockCoordinates.first += j;
        blockCoordinates.second += k;
        updateGrid(gameState);
    }
}

// this is unefficient one which i thought but the better one works in a single iteration and does this work naturally

// void rowCheck(vector<vector<int>>&gameState) {
//     int gsRow = gameState.size();
//     int gsCol = gameState[0].size();
//     int val = gsCol-2;
//     int coordinate = -1;
//     int count = 0;
//     for(int i = gsRow-2 ; i>=0;--i) {
//          count = 0;
//         for(int j = 1;j<gsCol-1;++j) {
//             if(gameState[i][j] == 1) ++count;
//         }
//         if(count == val) {
//             coordinate = i;
//             break;
//         }
//     }
//     if(coordinate != -1) {
//         int k = coordinate-1;
//         for(;k>=0;--k) {
//             count = 0;
//             for(int j = 1;j<gsCol-1;++j) {
//                 if(gameState[k][j] == 1) ++count;
//             }
//             if(count != val) break;
//         }
//         while(k>=0) {
//             for(int j = 1;j<gsCol-1;++j) {
//                 gameState[coordinate][j] = gameState[k][j];
//             }
//             --k;
//             --coordinate;
//         }
//         while(coordinate>=0) {
//             for(int j = 1;j<gsCol-1;++j) {
//                 gameState[coordinate][j] = 0;
//             }
//             --coordinate;
//         }
//         updateGrid(gameState);
//     }
// }

void rowCheck(vector<vector<int>> &gameState)
{
    int writeRow = -1;
    int gsRow = gameState.size();
    int gsCol = gameState[0].size();
    int count = 0;
    for (int i = gsRow - 2; i >= 0; --i)
    {
        count = 0;
        for (int j = 1; j < gsCol - 1; ++j)
        {
            if (gameState[i][j] == 1)
                ++count;
        }
        if (count == gsCol - 2)
        {
            writeRow = i;
            break;
        }
    }
    if (writeRow == -1)
        return;
    ++score;
    for (int i = writeRow - 1; i >= 0; --i)
    {
        count = 0;
        for (int j = 1; j < gsCol - 1; ++j)
        {
            if (gameState[i][j] == 1)
                ++count;
        }
        if (count < gsCol - 2)
        {
            for (int j = 1; j < gsCol - 1; ++j)
            {
                gameState[writeRow][j] = gameState[i][j];
            }
            --writeRow;
        }
        else {
            ++score;
        }
    }
    while (writeRow >= 0)
    {
        for (int j = 1; j < gsCol - 1; ++j)
        {
            gameState[writeRow][j] = 0;
        }
        --writeRow;
    }
    napms(200);
    updateGrid(gameState);
}

void rotateClockWise(vector<vector<int>> &gameState)
{
    int tempBlock[4][4];
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            tempBlock[i][j] = 0;
        }
    }
    pair<int, int> blockOrigin = tetroidsOrigin[currentBlock];
    int minRow = 1e8;
    int minCol = 1e8;
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            if (fallingBlock[i][j] == 1)
            {
                int r = i - blockOrigin.first;
                int c = j - blockOrigin.second;
                int newCoordinateX = c+blockOrigin.first;
                int newCoordinateY = -r+blockOrigin.second;
                minRow = min(minRow, newCoordinateX);
                minCol = min(minCol, newCoordinateY);
            }
        }
    }
    for (int i  = 0;i<4;++i) {
        
        for(int j = 0;j<4;++j) {
            if(fallingBlock[i][j] == 1) {
                int r = i - blockOrigin.first;
                int c = j - blockOrigin.second;
                int newCoordinateX = c+blockOrigin.first - minRow;
                int newCoordinateY = -r+blockOrigin.second -minCol;
                tempBlock[newCoordinateX][newCoordinateY] = 1;
            }
        }
    }
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            fallingBlock[i][j] = tempBlock[i][j];
        }
    }
    updateGrid(gameState);
}