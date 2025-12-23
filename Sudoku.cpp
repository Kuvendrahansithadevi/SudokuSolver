#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

bool isSafe(vector<vector<int> > &board, int row, int col, int num, int n){
    for(int x=0;x<n;x++)
        if(board[row][x]==num || board[x][col]==num)
            return false;
    int sqrtN = sqrt(n);
    int startRow = row - row % sqrtN;
    int startCol = col - col % sqrtN;
    for(int i=0;i<sqrtN;i++)
        for(int j=0;j<sqrtN;j++)
            if(board[startRow+i][startCol+j]==num)
                return false;
    return true;
}

bool solveSudoku(vector<vector<int> > &board, int n){
    for(int row=0;row<n;row++){
        for(int col=0;col<n;col++){
            if(board[row][col]==0){
                for(int num=1;num<=n;num++){
                    if(isSafe(board,row,col,num,n)){
                        board[row][col]=num;
                        if(solveSudoku(board,n))
                            return true;
                        board[row][col]=0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}

void printBoard(vector<vector<int> > &board, int n){
    int sqrtN = sqrt(n);
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(j%sqrtN==0 && j!=0) cout<<"| ";
            cout<<board[i][j]<<" ";
        }
        cout<<endl;
        if((i+1)%sqrtN==0 && i!=n-1){
            for(int k=0;k<n + sqrtN -1;k++) cout<<"- ";
            cout<<endl;
        }
    }
}

int main(){
    int n;
    cout<<"Enter Sudoku size n (n must be a perfect square, e.g., 4, 9, 16): ";
    cin>>n;

    vector<vector<int> > board(n, vector<int>(n));
    cout<<"Enter the Sudoku puzzle row by row (use 0 for empty cells):\n";
    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++)
            cin>>board[i][j];

    if(solveSudoku(board,n)){
        cout<<"\nSolved Sudoku:\n";
        printBoard(board,n);
    } else
        cout<<"No solution exists.\n";
}

