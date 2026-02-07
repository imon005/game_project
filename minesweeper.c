#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8             // getting the side of the board
#define BOMBS 10           // no. of boms that we want to keep
#define BOMBVALUE -1       // value that denotes that it is bomb

int board[SIZE][SIZE];        // Internal board (numbers/bombs)
int revealed[SIZE][SIZE];     // Track revealed cells
int flags[SIZE][SIZE];        // Track flagged cells

int dx[] = {-1, -1, -1, 0, 1, 1, 1, 0};        // for checking the neighboring cell in all 8 dirction
int dy[] = {-1, 0, 1, 1, 1, 0, -1, -1};        // dx= direction in x axis , dy= direction in y axis

void initializeBoard();
void placeBombs();
void calculateNumbers();
void displayBoard();
void revealCell(int x, int y);
int isValid(int x, int y);
int checkWin();

int main() {
    int x, y;
    char move;
    srand(time(0));            // for getting random values at the start of the game 

    initializeBoard();

    while (1) {                // for making the loop infinite untill you win or stop
        displayBoard();       // show updated board each time

        printf("\nEnter move (r for reveal / f for flag) and coordinates (row col): ");
        scanf(" %c %d %d", &move, &x, &y);

        if (!isValid(x, y)) {
            printf(" Invalid coordinates. Try again.\n");
            continue;
        }

        if (move == 'f') {
            if (!revealed[x][y]) {
                flags[x][y] = !flags[x][y];  // toggle flag as .. i)if not flaged then flag and ii)if flaged then make it not flaged
            }
        } else if (move == 'r') {
            if (flags[x][y]) {
                printf("  Cell is flagged. Unflag before revealing.\n");
                continue;
            }
            if (board[x][y] == BOMBVALUE) {
                revealed[x][y] = 1;
                displayBoard();
                printf("\n You hit a bomb at (%d, %d)! Game Over.\n", x, y);
                break;
            } else {
                revealCell(x, y);
            }
        } else {
            printf(" Invalid move type. Use 'r' or 'f'.\n");
            continue;
        }

        if (checkWin()) {                                          // always checking the win chance
            displayBoard();
            printf("\n You cleared the board! You win!\n");
            break;
        }
    }

    return 0;
}

void initializeBoard() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = revealed[i][j] = flags[i][j] = 0;      // initializing every matrix to 0

    placeBombs();
    calculateNumbers();
}

void placeBombs() {
    int placed = 0;
    while (placed < BOMBS) {
        int x = rand() % SIZE;        //used rand to get random values which may or maynot be in the matrix range so we only get the remainder to get the range
        int y = rand() % SIZE;
        if (board[x][y] != BOMBVALUE) {           // checking not to keep more than one bomb in one cell
            board[x][y] = BOMBVALUE;
            placed++;                           // keeping count of the number of bomb placed
        }
    }
}

void calculateNumbers() {
    for (int i = 0; i < SIZE; i++)                          // before the start of the game only i have calculated the no of bombs beside and around that cell
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == BOMBVALUE) continue;              // we donot need to see if there is any neighbouring bomb beside a bombed cell 
            int count = 0;                                  // keeping the count of the neighbouring bommbs
            for (int d = 0; d < 8; d++) {                    // checking in all the direction 
                int ni = i + dx[d];                                      // ni= neighbouring to i 
                int nj = j + dy[d];                                      // nj= neighbouring to j
                if (isValid(ni, nj) && board[ni][nj] == BOMBVALUE)            // checking if the neighbouring cell countains boomb 
                    count++;                                                  // checking validity for the corner cells
            }
            board[i][j] = count;
        }
}

void displayBoard() {
    printf("\n   ");
    for (int i = 0; i < SIZE; i++)
        printf(" %d", i);
    printf("\n  _ _ _ _ _ _ _ _ _\n");

    for (int i = 0; i < SIZE; i++) {
        printf("%d | ", i);
        for (int j = 0; j < SIZE; j++) {                   // checking or all the cells and making them dispaly where revealed matrix value = 1
            if (revealed[i][j]) {                          //if cell revealed matrix is 1 then only display its values mainly when we click a cell that has bomb
                if (board[i][j] == BOMBVALUE)
                    printf("X ");
                else
                    printf("%d ", board[i][j]);
            } else if (flags[i][j]) {
                printf("F ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void revealCell(int x, int y) {
    if (!isValid(x, y) || revealed[x][y] || flags[x][y])
        return;
// when the inputed value is invalid and which is already reaveled or such cell which was flagged ... to reveal a flaged cell first unflag it

    revealed[x][y] = 1;          //else make the cell revealed

    if (board[x][y] == 0) {                         // checking the cells that are away from the boomb and recursively open them
        for (int d = 0; d < 8; d++) {
            int ni = x + dx[d];                     // checking the neighbouring cells that have been revealed
            int nj = y + dy[d];
            revealCell(ni, nj);                    // if the cell is valid then it agin checks for its neighbour
        }
    }
}

int isValid(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

int checkWin() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] != BOMBVALUE && !revealed[i][j])   // if there are certain cells that donot have bombs and are yet not revealed
                return 0;                                      // then no win chnace
    return 1;                                                  // else if all the cells are revealed whch are not bomb then win
}
