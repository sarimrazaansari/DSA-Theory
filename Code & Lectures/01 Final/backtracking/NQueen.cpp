#include <iostream>
using namespace std;

int board[4][4]={0};

bool isSafe(int r, int c){
    //same col
    for (int i = 0; i < r; i++){
        if(board[i][c]==1) return false;
    }
    
    for(int i=r-1, j=c-1; i>=0 && j>=0; i--,j--){
        if(board[i][j]==1) return false;
    }

    for(int i=r-1,j=c+1;i>=0 && j<4;i--,j++){
        if(board[i][j]==1) return false;
    }
    return true;
}

bool NQueen(int row){
    if(row==4) return true;

    for (int col = 0; col < 4; col++){

        if(isSafe(row,col)){
            board[row][col]=1;

            if(NQueen(row+1)) return true;

            board[row][col]=0;
        }
        
    }
    
    return false;
}

void displayBoard()
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (board[i][j] == 1)
                cout << "Q ";
            else
                cout << ". ";
        }

        cout << endl;
    }
}

int main(){
    if(NQueen(0));
        displayBoard();
}