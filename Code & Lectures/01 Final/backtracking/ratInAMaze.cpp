#include <iostream>
using namespace std;
#define N 4

int maze[N][N] =
{
    {1, 0, 0, 0},
    {1, 1, 0, 1},
    {0, 1, 0, 0},
    {0, 1, 1, 1}
};

int visited[N][N]={0};

bool isSafe(int row, int col){

    return (row>=0 && row<N  && col>=0 && col<N
    && maze[row][col]==1 && visited[row][col]==0);

}

void solution(int row, int col){
    if(row==N-1 && col==N-1){
        visited[row][col]=1;

        //display
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
            {
                cout<<visited[i][j]<<" ";
            }
            cout<<endl;
        }

        return;
    }

    visited[row][col]=1;

    

    if(isSafe(row+1,col)) solution(row+1,col);
    if(isSafe(row,col+1)) solution(row,col+1);
    if(isSafe(row-1,col)) solution(row-1,col);
    if(isSafe(row,col-1)) solution(row,col-1);

    visited[row][col]=0;
    
}

void start(){
    solution(0,0);
}

int main(){
    start();
    
}