#include<stdio.h>
#include<stdlib.h>
#include<windows.h>
#include<time.h>
#include <conio.h>


//DIMENSIONS
#define CELL_WIDTH 10
#define CELL_HEIGHT 5
#define BOARD_OFFSET_X 30
#define BOARD_OFFSET_Y 4

//KEYS
#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_LEFT 75
#define KEY_RIGHT 77
#define ENTER 13

//PLAYERS SYMBOLS
char playerX = 'x';
char playerO = 'o';
char board[3][3];


//UTILITY - HELPER FUNCTIONS
int getCellX(int col){
    return col * CELL_WIDTH + CELL_WIDTH/2 + BOARD_OFFSET_X;
}
int getCellY(int row){
    return row *CELL_HEIGHT + CELL_HEIGHT/2 + BOARD_OFFSET_Y;
}
void SetColor (int color){
    WORD wColor;
    HANDLE hsOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO consleScreen;
    if (GetConsoleScreenBufferInfo(hsOut, &consleScreen))
    {
        wColor =(consleScreen.wAttributes &0xF0)+(color &0x0F);
        SetConsoleTextAttribute(hsOut,wColor);
    }
}
void gotoxy(int x, int y){
    COORD coord ={0,0};
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),coord);
}    


///////////STEP ONE "Initialize board is used to  set up an empty 3x3 board"////////
void initBoard(){
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            board[i][j]=' ';
        }    
    }
    
}

//////////STEP TWO "Drawing functions are used for dimensions and place elements"///////
void drawBoard() {
    for (int k = 1; k <= 2; ++k) {
        int x = BOARD_OFFSET_X + k * CELL_WIDTH;
        for (int y = 0; y <= 3 * CELL_HEIGHT; ++y) {
            gotoxy(x, BOARD_OFFSET_Y + y);
            putchar('|'); // PLACING COLN
        }
    }
    for (int k = 1; k <= 2; ++k) {
        int y = BOARD_OFFSET_Y + k * CELL_HEIGHT;
        gotoxy(BOARD_OFFSET_X, y);
        for (int x = 0; x <= 3 * CELL_WIDTH; ++x) 
        putchar('-'); // PLACING ROWS
    }
}

void drawSymbol(int row , int col , char symbol){
    gotoxy(getCellX(col),getCellY(row));
    putchar(symbol);
}


// STEP THREE "for user navigation with arrow keys, skipping filled cells"
void moveCursor(int *row, int* col , int blockedRow , int blockedCol){

    int newRow = *row + blockedRow;
    int newCol = *col + blockedCol;
    while (newRow >= 0 && newRow<3 && newCol >=0 && newCol <3 )
    {
        if (board[newRow][newCol] == ' ')
        {
            *row = newRow;
            *col = newCol;
            return;
        }
        newRow+= blockedRow;
        newCol+=blockedCol;
        
    }
    
}

//STEP FOUR "players alternate turns"
void playerTurnByReference(char *currentPlayer){
    *currentPlayer = (*currentPlayer == playerX) ? playerO : playerX ;
}


//STEP FIVE " check winning"
int checkWinner(){
    for (int i = 0; i < 3; i++)
    {
       if (board[i][0] != ' ' && board[i][0] == board[i][1]&& board[i][1]== board[i][2]) return 1;
       
       if (board[0][i] != ' ' && board[0][i] == board[1][i]&& board[1][i]== board[2][i]) return 1;
      
       if (board[0][0] != ' ' && board[0][0] == board[1][1]&& board[1][1]== board[2][2]) return 1;
    
       if (board[0][2] != ' ' && board[0][2] == board[1][1]&& board[1][1]== board[2][0]) return 1;    
    }
    return 0;
}


//Helper
void redrawAllSymbols(void) {
    // Helper: after drawing the grid, redraw placed X/O
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (board[r][c] != ' ')
                drawSymbol(r, c, board[r][c]);
}


//STEP SIX "controller method"
void playing(){
    int row = 0 ; int col = 0;
    char currentPlayerSymbol = playerX;
    int moves = 0;

    initBoard();
    system("cls");
    drawBoard();
     //previewNextMove(row,col,currentPlayerSymbol);
    gotoxy(getCellX(col),getCellY(row));
    while (moves <9)
    {
        int key = getch();
        if (key == -32 || key == 0 )
          key = getch();
        switch (key){

            case KEY_DOWN:
                moveCursor(&row,&col,1,0);
                break;
            case KEY_UP:
                moveCursor(&row,&col,-1,0);
                break;
            case KEY_RIGHT:
                moveCursor(&row,&col,0,1);
                break;
            case KEY_LEFT:
                moveCursor(&row,&col,0,-1);
                break;
            case ENTER:
                if(board[row][col] == ' '){
                    board[row][col] = currentPlayerSymbol;
                    drawSymbol(row,col,currentPlayerSymbol);
                    moves++;
                    if(checkWinner()){
                        gotoxy(0,30);
                        printf("we have a winneeeer");
                        return;
                    }
                    if(moves==9) break;
                    playerTurnByReference(&currentPlayerSymbol);
                }
                break;
        }
        gotoxy(getCellX(col),getCellY(row));

    }

    gotoxy(0,30);
    printf("draw");
    


}


int main(){
    system("cls");
   // initBoard();
    playing();
    return 0;
}

