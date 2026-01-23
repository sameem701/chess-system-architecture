// Online C++ compiler to run C++ program online
#include <iostream>
#include<vector>
#include<string>
#include<array>
#include<vector>
#include <utility>
using namespace std;



class board{
public:
int squares[8][8];  

void setboard(int x[8][8] ){
for(int i=0;i<8;i++){
    for(int j=0;j<8;i++){
        squares[i][j]=x[i][j];
}}
}

void getboard(int x[8][8] ){
for(int i=0;i<8;i++){
    for(int j=0;j<8;i++){
        cout<< squares [i][j];
}}
}

};

class Piece{
protected:
bool colour;
char type;

Piece(bool c,char t){
colour = c;
type = t;
}    
};

class Square: public Piece {
public:
bool isEmpty;
Square(bool c,char t,bool isEmpty): Piece(c,t), isEmpty(isEmpty){}
};


void queenMoves(){
int x;  //current row
int y;  //current column

int r=x;
int c=y;
vector<pair<int, int>> QueenMoves={};

//straight moves
//right
while(r<8){
QueenMoves.push_back(make_pair(r+1,c));
r++;
}
r=x;
//left
while(r>0){
QueenMoves.push_back(make_pair(r-1,c));
r--;
}
r=x;
//upwards
while(c<8){
QueenMoves.push_back(make_pair(r,c+1));
c++;
}
c=y;
//downwards
while(c>0){
QueenMoves.push_back(make_pair(r,c-1));
c--;
}
c=y;

//diagonal moves
// right and upwards
while(r<8 && c<8){
QueenMoves.push_back(make_pair(r+1,c+1));
r++;
c++;
}
r=x;
c=y;

// right and downwards
while(r<8 && c>0){
QueenMoves.push_back(make_pair(r+1,c-1));
r++;
c--;
}
r=x;
c=y;

// left and upwards
while(r>0 && c<8){
QueenMoves.push_back(make_pair(r-1,c+1));
r--;
c++;
}
r=x;
c=y;

// left and downwards
while(r>0 && c>0){
QueenMoves.push_back(make_pair(r-1,c-1));
r--;
c--;
}
r=x;
c=y;

}
   


int main(){
return 0;    
}