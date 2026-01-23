#include <iostream>
#include <vector>
#include <queue>
#include<string>
#include <tuple>
using namespace std;

void clear() {
	cout<<"\033[2J\033[H";
}

// Define a struct to represent coordinates
class Coordinate {
	public:
		int x;  // signifies co-ordinates of the peice's current position
		int y;

		Coordinate(int x1,int y1) {
			x=x1;
			y=y1;
		}
};


class Piece {
	public:
		char color;
		string name;

		Piece() : color(' '), name("") {} // Default constructor
		Piece(char col,string n) {
			color=col;
			name=n;
		}

		virtual void dummy() {}
};



class Board {
	public:
		vector<vector<Piece*>> board;

		Board() {
			board.resize(8, vector<Piece*>(8, nullptr));
		}

		bool isOccupied(int x,int y) {

			if(board[x][y] != nullptr) {
				return true;
			}
			return false;
		}

		friend void setpieces(Board& test);


};



class Pawn : public Piece {

	protected:
		queue<Coordinate>myMoves;
		queue<Coordinate>forKing;

	public:
		Pawn(char mycolour, string name) : Piece(mycolour, name) {}




		void virtual set(int row, int col, Board& b) {
			int r = row;
			int c = col;  // current x and y co-ordinates

// r is handling the vertical movement and c is handling the horizontal movement



// collecting all possible myMoves for the Pawn
// for colour white
			if(color=='W') {
// one step
				if(r+1<8 && !b.isOccupied(r+1,c)) {
					myMoves.push({r+1,c});
				}
				r=row;
				c=col;

//two step
				if(r==1 && (!b.isOccupied(r+1,c) && !b.isOccupied(r+2,c) )) {
					myMoves.push({r+2,c});
				}
				r=row;
				c=col;

//diagonal moves
//right
				if ((r+1<8 && c+1<8) && !b.isOccupied(r+1,c+1)) {
					forKing.push({r+1,c+1});
				}

				else if((r+1<8 && c+1<8) && b.isOccupied(r+1,c+1)) {
					if(b.board[r+1][c+1]->color != color) {
						myMoves.push({r+1,c+1});
						forKing.push({r+1,c+1});
					} else {
						forKing.push({r+1,c+1});
					}
				}
				r=row;
				c=col;

//left
				if((r+1<8 && c-1>=0) && !b.isOccupied(r+1,c-1)) {
					forKing.push({r+1,c-1});
				}

				else if((r+1<8 && c-1>=0) && b.isOccupied(r+1,c-1)) {
					if(b.board[r+1][c-1]->color != color) {
						myMoves.push({r+1,c-1});
						forKing.push({r+1,c-1});
					} else {
						forKing.push({r+1,c-1});
					}
				}
				r=row;
				c=col;
			}

// for colour black
			if(color=='B') {
// one step
				if(r-1>=0 && !b.isOccupied(r-1,c)) {
					myMoves.push({r-1,c});
				}
				r=row;
				c=col;

//two step
				if(r==6 && (!b.isOccupied(r-1,c) && !b.isOccupied(r-2,c) )) {
					myMoves.push({r-2,c});
				}
				r=row;
				c=col;

//diagonal moves
//right
				if((r-1>=0 && c+1<8) && !b.isOccupied(r-1,c+1)) {
					forKing.push({r-1,c+1});
				}

				else if((r-1>=0 && c+1<8) && b.isOccupied(r-1,c+1)) {
					if(b.board[r-1][c+1]->color != color) {
						myMoves.push({r-1,c+1});
						forKing.push({r-1,c+1});
					} else {
						forKing.push({r-1,c+1});
					}
				}
				r=row;
				c=col;

//left
				if ((r-1>=0 && c-1>=0) && !b.isOccupied(r-1,c-1)) {
					forKing.push({r-1,c-1});
				}

				else if((r-1>=0 && c-1>=0) && b.isOccupied(r-1,c-1)) {
					if(b.board[r-1][c-1]->color != color) {
						myMoves.push({r-1,c-1});
						forKing.push({r-1,c-1});
					} else {
						forKing.push({r-1,c-1});
					}
				}
				r=row;
				c=col;


			}


		}

		void empty() {
			while(!myMoves.empty()) {
				myMoves.pop();
			}

			while(!forKing.empty()) {
				forKing.pop();
			}

		}


		virtual queue<Coordinate>& getmyMoves() {
			return myMoves;
		}

		virtual queue<Coordinate>& getforKing() {
			return forKing;
		}

};



class Horse: public Piece {

	protected:
		queue<Coordinate>myMoves;
		queue<Coordinate>forKing;
	public:
		Horse(char mycolour,string name):Piece(mycolour,name) {}

		void set(int row, int col, Board& b) {
			int r = row;
			int c = col;  // current x and y co-ordinates


// r is handling the vertical movement and c is handling the horizontal movement

// collecting all possible moves for the Horse
// 2 up, 1 right
			if((r-2>=0 && c+1<8) && !b.isOccupied(r-2,c+1)) {
				myMoves.push({r-2,c+1});
				forKing.push({r-2,c+1});
			} else if((r-2>=0 && c+1<8) && b.isOccupied(r-2,c+1)) {
				if(b.board[r-2][c+1]->color!=color) {
					myMoves.push({r-2,c+1});
					forKing.push({r-2,c+1});
				} else {
					forKing.push({r-2,c+1});
				}
			}
			r=row;
			c=col;


// 2 up, 1 left
			if((r-2>=0 && c-1>=0) && !b.isOccupied(r-2,c-1)) {
				myMoves.push({r-2,c-1});
				forKing.push({r-2,c-1});
			} else if((r-2>=0 && c-1>=0) && b.isOccupied(r-2,c-1)) {
				if(b.board[r-2][c-1]->color!=color) {
					myMoves.push({r-2,c-1});
					forKing.push({r-2,c-1});
				} else {
					forKing.push({r-2,c-1});
				}
			}
			r=row;
			c=col;


// 1 up, 2 right
			if((r-1>=0 && c+2<8) && !b.isOccupied(r-1,c+2)) {
				myMoves.push({r-1,c+2});
				forKing.push({r-1,c+2});
			} else if((r-1>=0 && c+2<8) && b.isOccupied(r-1,c+2)) {
				if(b.board[r-1][c+2]->color!=color) {
					myMoves.push({r-1,c+2});
					forKing.push({r-1,c+2});
				} else {
					forKing.push({r-1,c+2});
				}
			}
			r=row;
			c=col;


// 1 up, 2 left
			if((r-1>=0 && c-2>=0) && !b.isOccupied(r-1,c-2)) {
				myMoves.push({r-1,c-2});
				forKing.push({r-1,c-2});
			} else if((r-1>=0 && c-2>=0) && b.isOccupied(r-1,c-2)) {
				if(b.board[r-1][c-2]->color!=color) {
					myMoves.push({r-1,c-2});
					forKing.push({r-1,c-2});
				} else {
					forKing.push({r-1,c-2});
				}
			}
			r=row;
			c=col;


// 1 down, 2 right
			if((r+1<8 && c+2<8) && !b.isOccupied(r+1,c+2)) {
				myMoves.push({r+1,c+2});
				forKing.push({r+1,c+2});
			} else if((r+1<8 && c+2<8) && b.isOccupied(r+1,c+2)) {
				if(b.board[r+1][c+2]->color!=color) {
					myMoves.push({r+1,c+2});
					forKing.push({r+1,c+2});
				} else {
					forKing.push({r+1,c+2});
				}
			}
			r=row;
			c=col;


// 1 down, 2 left
			if((r+1<8 && c-2>=0) && !b.isOccupied(r+1,c-2)) {
				myMoves.push({r+1,c-2});
				forKing.push({r+1,c-2});
			} else if((r+1<8 && c-2>=0) && b.isOccupied(r+1,c-2)) {
				if(b.board[r+1][c-2]->color!=color) {
					myMoves.push({r+1,c-2});
					forKing.push({r+1,c-2});
				} else {
					forKing.push({r+1,c-2});
				}
			}
			r=row;
			c=col;


// 2 down, 1 right
			if((r+2<8 && c+1<8) && !b.isOccupied(r+2,c+1)) {
				myMoves.push({r+2,c+1});
				forKing.push({r+2,c+1});
			} else if((r+2<8 && c+1<8) && b.isOccupied(r+2,c+1)) {
				if(b.board[r+2][c+1]->color!=color) {
					myMoves.push({r+2,c+1});
					forKing.push({r+2,c+1});
				} else {
					forKing.push({r+2,c+1});
				}
			}
			r=row;
			c=col;


// 2 down, 1 left
			if((r+2<8 && c-1>=0) && !b.isOccupied(r+2,c-1)) {
				myMoves.push({r+2,c-1});
				forKing.push({r+2,c-1});
			} else if((r+2<8 && c-1>=0) && b.isOccupied(r+2,c-1)) {
				if(b.board[r+2][c-1]->color!=color) {
					myMoves.push({r+2,c-1});
					forKing.push({r+2,c-1});
				} else {
					forKing.push({r+2,c-1});
				}
			}
			r=row;
			c=col;


		}

		void empty() {
			while(!myMoves.empty()) {
				myMoves.pop();
			}

			while(!forKing.empty()) {
				forKing.pop();
			}

		}

		virtual queue<Coordinate>& getmyMoves() {
			return myMoves;
		}

		queue<Coordinate>& getforKing() {
			return forKing;
		}

};


class Bishop: public Piece {

	protected:
		queue<Coordinate>myMoves;
		queue<Coordinate>forKing;
		queue<Coordinate>forCheck;

	public:
		Bishop(char mycolour,string name):Piece(mycolour,name) {}

		void set(int row, int col, Board& b) {
			int r = row;
			int c = col;  // current x and y co-ordinates


// r is handling the vertical movement and c is handling the horizontal movement


// collecting all possible moves for the Bishop
//upwards and to the right
			while(r>=0 && c<8) {
				if((r-1>=0 && c+1<8) && !b.isOccupied(r-1,c+1)) {
					myMoves.push({r-1,c+1});
					forKing.push({r-1,c+1});
					forCheck.push({r-1,c+1});
					r--;
					c++;
				}

				else if((r-1>=0 && c+1<8) && b.isOccupied(r-1,c+1)) {
					if(b.board[r-1][c+1]->color != color) {
						myMoves.push({r-1,c+1});
						forKing.push({r-1,c+1});
						forCheck.push({r-1,c+1});

						if(b.board[r-1][c+1]->name[0]=='k' || b.board[r-1][c+1]->name[0]=='K') {
							forCheck.push({r-2,c+2});
							break;
						}
						break;
					} else {
						forKing.push({r-1,c+1});
						forCheck.push({r-1,c+1});
						break;
					}
				} else {
					break;
				}
			}
			r=row;
			c=col;


//upwards and to the left
			while(r>=0 && c>=0) {
				if((r-1>=0 && c-1>=0) && !b.isOccupied(r-1,c-1)) {
					myMoves.push({r-1,c-1});
					forKing.push({r-1,c-1});
					forCheck.push({r-1,c-1});
					r--;
					c--;
				} else if((r-1>=0 && c-1>=0) && b.isOccupied(r-1,c-1)) {
					if(b.board[r-1][c-1]->color != color) {
						myMoves.push({r-1,c-1});
						forKing.push({r-1,c-1});
						forCheck.push({r-1,c-1});

						if(b.board[r-1][c-1]->name[0]=='k' || b.board[r-1][c-1]->name[0]=='K') {
							forCheck.push({r-2,c-2});
							break;
						}
						break;
					} else {
						forKing.push({r-1,c-1});
						forCheck.push({r-1,c-1});
						break;
					}
				} else {
					break;
				}
			}
			r=row;
			c=col;

//downwards and to the right
			while(r<8 && c<8) {
				if((r+1<8 && c+1<8) && !b.isOccupied(r+1,c+1)) {
					myMoves.push({r+1,c+1});
					forKing.push({r+1,c+1});
					forCheck.push({r+1,c+1});
					r++;
					c++;
				} else if((r+1<8 && c+1<8) && b.isOccupied(r+1,c+1)) {
					if(b.board[r+1][c+1]->color != color) {
						myMoves.push({r+1,c+1});
						forKing.push({r+1,c+1});
						forCheck.push({r+1,c+1});

						if(b.board[r+1][c+1]->name[0]=='k' || b.board[r+1][c+1]->name[0]=='K') {
							forCheck.push({r+2,c+2});
							break;
						}
						break;
					} else {
						forKing.push({r+1,c+1});
						forCheck.push({r+1,c+1});
						break;
					}
				} else {
					break;
				}
			}
			r=row;
			c=col;


//downwards and to left
			while(r<8 && c>=0) {
				if((r+1<8 && c-1>=0) && !b.isOccupied(r+1,c-1)) {
					myMoves.push({r+1,c-1});
					forKing.push({r+1,c-1});
					forCheck.push({r+1,c-1});
					r++;
					c--;
				} else if((r+1<8 && c-1>=0) && b.isOccupied(r+1,c-1)) {
					if(b.board[r+1][c-1]->color != color) {
						myMoves.push({r+1,c-1});
						forKing.push({r+1,c-1});
						forCheck.push({r+1,c-1});

						if(b.board[r+1][c-1]->name[0]=='k' || b.board[r+1][c-1]->name[0]=='K') {
							forCheck.push({r+2,c-2});
							break;
						}
						break;
					} else {
						forKing.push({r+1,c-1});
						forCheck.push({r+1,c-1});
						break;
					}
				} else {
					break;
				}
			}
			r=row;
			c=col;


		}

		void empty() {
			while(!myMoves.empty()) {
				myMoves.pop();
			}

			while(!forKing.empty()) {
				forKing.pop();
			}
			while(!forCheck.empty()) {
				forCheck.pop();
			}

		}


		virtual queue<Coordinate>& getmyMoves() {
			return myMoves;
		}

		queue<Coordinate>& getforKing() {
			return forKing;
		}

		queue<Coordinate>& getforCheck() {
			return forCheck;
		}

};



class Rook: public Piece {

	protected:
		queue<Coordinate>myMoves;
		queue<Coordinate>forKing;
		queue<Coordinate>forCheck;

	public:
		Rook (char mycolour,string name):Piece(mycolour,name) {}

		void set(int row, int col, Board& b) {
			int r = row;
			int c = col;  // current x and y co-ordinates


// collecting all possible moves for the rook
// to the right
			while(c<8) {
				if(c+1<8 && !b.isOccupied(r,c+1)) {
					myMoves.push({r, c+1});
					forKing.push({r, c+1});
					forCheck.push({r, c+1});
					c++;
				} else if(c+1<8 && b.isOccupied(r,c+1)) {
					if(b.board[r][c+1]->color != color) {
						myMoves.push({r, c+1});
						forKing.push({r, c+1});
						forCheck.push({r, c+1});

						if(b.board[r][c+1]->name[0]=='k' || b.board[r][c+1]->name[0]=='K') {
							forCheck.push({r,c+2});
							break;
						}
						break;
					} else {
						forKing.push({r, c+1});
						forCheck.push({r, c+1});
						break;
					}
				} else {
					break;
				}
			}
			r=row;
			c=col;

// to the left
			while(c>=0) {
				if(c-1>=0 && !b.isOccupied(r,c-1)) {
					myMoves.push({r, c-1});
					forKing.push({r, c-1});
					forCheck.push({r, c-1});
					c--;
				} else if(c-1>=0 && b.isOccupied(r,c-1)) {
					if(b.board[r][c-1]->color != color) {
						myMoves.push({r, c-1});
						forKing.push({r, c-1});
						forCheck.push({r, c-1});

						if(b.board[r][c-1]->name[0]=='k' || b.board[r][c-1]->name[0]=='K') {
							forCheck.push({r,c-2});
							break;
						}
						break;
					} else {
						forKing.push({r, c-1});
						forCheck.push({r, c-1});
						break;
					}
				} else {
					break;
				}
			}
			r=row;
			c=col;

// upwards
			while(r>=0) {
				if(r-1>=0 && !b.isOccupied(r-1,c)) {
					myMoves.push({r-1,c});
					forKing.push({r-1,c});
					forCheck.push({r-1,c});
					r--;
				} else if(r-1>=0 && b.isOccupied(r-1,c)) {
					if(b.board[r-1][c]->color != color) {
						myMoves.push({r-1,c});
						forKing.push({r-1,c});
						forCheck.push({r-1,c});

						if(b.board[r-1][c]->name[0]=='k' || b.board[r-1][c]->name[0]=='K') {
							forCheck.push({r-2,c});
							break;
						}
						break;
					} else {
						forKing.push({r-1,c});
						forCheck.push({r-1,c});
						break;
					}
				} else {
					break;
				}
			}
			r=row;
			c=col;

//downwards
			while(r<8) {
				if(r+1<8 && !b.isOccupied(r+1,c)) {
					myMoves.push({r+1,c});
					forKing.push({r+1,c});
					forCheck.push({r+1,c});
					r++;
				} else if(r+1<8 && b.isOccupied(r+1,c)) {
					if(b.board[r+1][c]->color != color) {
						myMoves.push({r+1,c});
						forKing.push({r+1,c});
						forCheck.push({r+1,c});

						if(b.board[r+1][c]->name[0]=='k' || b.board[r+1][c]->name[0]=='K') {
							forCheck.push({r+2,c});
							break;
						}
						break;
					} else {
						forKing.push({r+1,c});
						forCheck.push({r+1,c});
						break;
					}
				} else {
					break;
				}
			}
			r=row;
			c=col;

		}

		void empty() {
			while(!myMoves.empty()) {
				myMoves.pop();
			}

			while(!forKing.empty()) {
				forKing.pop();
			}

			while(!forCheck.empty()) {
				forCheck.pop();
			}
		}

		virtual queue<Coordinate>& getmyMoves() {
			return myMoves;
		}

		queue<Coordinate>& getforKing() {
			return forKing;
		}

		queue<Coordinate>& getforCheck() {
			return forCheck;
		}

};


class Queen: public Piece {

	protected:
		queue<Coordinate>myMoves;
		queue<Coordinate>forKing;
		queue<Coordinate>forCheck;

	public:
		Queen(char mycolour,string name):Piece(mycolour,name) {}

		void set(int row, int col, Board& b) {
			int r = row;
			int c = col;  // current x and y co-ordinates


// collecting all possible moves for the Queen
// to the right
			while(c<8) {
				if(c+1<8 && !b.isOccupied(r,c+1)) {
					myMoves.push({r, c+1});
					forKing.push({r, c+1});
					forCheck.push({r, c+1});
					c++;
				} else if(c+1<8 && b.isOccupied(r,c+1)) {
					if(b.board[r][c+1]->color != color) {
						myMoves.push({r, c+1});
						forKing.push({r, c+1});
						forCheck.push({r, c+1});

						if(b.board[r][c+1]->name[0]=='k' || b.board[r][c+1]->name[0]=='K') {
							forCheck.push({r,c+2});
							break;
						}
						break;
					} else {
						forKing.push({r, c+1});
						forCheck.push({r, c+1});
						break;
					}
				} else {
					break;
				}
			}
			r=row;
			c=col;


// to the left
			while(c>=0) {
				if(c-1>=0 && !b.isOccupied(r,c-1)) {
					myMoves.push({r, c-1});
					forKing.push({r, c-1});
					forCheck.push({r, c-1});
					c--;
				} else if(c-1>=0 && b.isOccupied(r,c-1)) {
					if(b.board[r][c-1]->color != color) {
						myMoves.push({r, c-1});
						forKing.push({r, c-1});
						forCheck.push({r, c-1});

						if(b.board[r][c-1]->name[0]=='k' || b.board[r][c-1]->name[0]=='K') {
							forCheck.push({r,c-2});
							break;
						}
						break;
					} else {
						forKing.push({r, c-1});
						forCheck.push({r, c-1});
						break;
					}
				} else {
					break;
				}
			}
			r=row;
			c=col;


// upwards
			while(r>=0) {
				if(r-1>=0 && !b.isOccupied(r-1,c)) {
					myMoves.push({r-1,c});
					forKing.push({r-1,c});
					forCheck.push({r-1,c});
					r--;
				} else if(r-1>=0 && b.isOccupied(r-1,c)) {
					if(b.board[r-1][c]->color != color) {
						myMoves.push({r-1,c});
						forKing.push({r-1,c});
						forCheck.push({r-1,c});

						if(b.board[r-1][c]->name[0]=='k' || b.board[r-1][c]->name[0]=='K') {
							forCheck.push({r-2,c});
							break;
						}
						break;
					} else {
						forKing.push({r-1,c});
						forCheck.push({r-1,c});
						break;
					}
				} else {
					break;
				}
			}
			r=row;
			c=col;

//downwards
			while(r<8) {
				if(r+1<8 && !b.isOccupied(r+1,c)) {
					myMoves.push({r+1,c});
					forKing.push({r+1,c});
					forCheck.push({r+1,c});
					r++;
				} else if(r+1<8 && b.isOccupied(r+1,c)) {
					if(b.board[r+1][c]->color != color) {
						myMoves.push({r+1,c});
						forKing.push({r+1,c});
						forCheck.push({r+1,c});

						if(b.board[r+1][c]->name[0]=='k' || b.board[r+1][c]->name[0]=='K') {
							forCheck.push({r+2,c});
							break;
						}
						break;
					} else {
						forKing.push({r+1,c});
						forCheck.push({r+1,c});
						break;
					}
				} else {
					break;
				}
			}
			r=row;
			c=col;


//upwards and to the right
			while(r>=0 && c<8) {
				if((r-1>=0 && c+1<8) && !b.isOccupied(r-1,c+1)) {
					myMoves.push({r-1,c+1});
					forKing.push({r-1,c+1});
					forCheck.push({r-1,c+1});
					r--;
					c++;
				} else if((r-1>=0 && c+1<8) && b.isOccupied(r-1,c+1)) {
					if(b.board[r-1][c+1]->color != color) {
						myMoves.push({r-1,c+1});
						forKing.push({r-1,c+1});
						forCheck.push({r-1,c+1});

						if(b.board[r-1][c+1]->name[0]=='k' || b.board[r-1][c+1]->name[0]=='K') {
							forCheck.push({r-2,c+2});
							break;
						}
						break;
					} else {
						forKing.push({r-1,c+1});
						forCheck.push({r-1,c+1});
						break;
					}
				} else {
					break;
				}
			}
			r=row;
			c=col;


//upwards and to the left
			while(r>=0 && c>=0) {
				if((r-1>=0 && c-1>=0) && !b.isOccupied(r-1,c-1)) {
					myMoves.push({r-1,c-1});
					forKing.push({r-1,c-1});
					forCheck.push({r-1,c-1});
					r--;
					c--;
				} else if((r-1>=0 && c-1>=0) && b.isOccupied(r-1,c-1)) {
					if(b.board[r-1][c-1]->color != color) {
						myMoves.push({r-1,c-1});
						forKing.push({r-1,c-1});
						forCheck.push({r-1,c-1});

						if(b.board[r-1][c-1]->name[0]=='k' || b.board[r-1][c-1]->name[0]=='K') {
							forCheck.push({r-2,c-2});
							break;
						}
						break;
					} else {
						forKing.push({r-1,c-1});
						forCheck.push({r-1,c-1});
						break;
					}
				} else {
					break;
				}
			}
			r=row;
			c=col;


//downwards and to the right
			while(r<8 && c<8) {
				if((r+1<8 && c+1<8) && !b.isOccupied(r+1,c+1)) {
					myMoves.push({r+1,c+1});
					forKing.push({r+1,c+1});
					forCheck.push({r+1,c+1});
					r++;
					c++;
				} else if((r+1<8 && c+1<8) && b.isOccupied(r+1,c+1)) {
					if(b.board[r+1][c+1]->color != color) {
						myMoves.push({r+1,c+1});
						forKing.push({r+1,c+1});
						forCheck.push({r+1,c+1});

						if(b.board[r+1][c+1]->name[0]=='k' || b.board[r+1][c+1]->name[0]=='K') {
							forCheck.push({r+2,c+2});
							break;
						}
						break;
					} else {
						forKing.push({r+1,c+1});
						forCheck.push({r+1,c+1});
						break;
					}
				} else {
					break;
				}
			}
			r=row;
			c=col;


//downwards and to left
			while(r<8 && c>=0) {
				if((r+1<8 && c-1>=0) && !b.isOccupied(r+1,c-1)) {
					myMoves.push({r+1,c-1});
					forKing.push({r+1,c-1});
					forCheck.push({r+1,c-1});
					r++;
					c--;
				} else if((r+1<8 && c-1>=0) && b.isOccupied(r+1,c-1)) {
					if(b.board[r+1][c-1]->color != color) {
						myMoves.push({r+1,c-1});
						forKing.push({r+1,c-1});
						forCheck.push({r+1,c-1});

						if(b.board[r+1][c-1]->name[0]=='k' || b.board[r+1][c-1]->name[0]=='K') {
							forCheck.push({r+2,c-2});
							break;
						}
						break;
					} else {
						forKing.push({r+1,c-1});
						forCheck.push({r+1,c-1});
						break;
					}
				} else {
					break;
				}
			}
			r=row;
			c=col;


		}

		void empty() {
			while(!myMoves.empty()) {
				myMoves.pop();
			}

			while(!forKing.empty()) {
				forKing.pop();
			}

			while(!forCheck.empty()) {
				forCheck.pop();
			}

		}

		virtual queue<Coordinate>& getmyMoves() {
			return myMoves;
		}


		queue<Coordinate>& getforKing() {
			return forKing;
		}

		queue<Coordinate>& getforCheck() {
			return forCheck;
		}

};






class King: public Piece {

	protected:
		queue<Coordinate>myMoves;
		queue<Coordinate>Opposition;
		queue<Coordinate>final;

	public:
		King(char mycolour,string name):Piece(mycolour,name) {}


		void set(int row, int col, Board& b) {
			int r = row;
			int c = col;  // current x and y co-ordinates

// collecting all possible moves for the King

// up
			if(r-1>=0 && !b.isOccupied(r-1,c)) {
				myMoves.push({r-1,c});
			} else if(r-1>=0 && b.isOccupied(r-1,c)) {
				if(b.board[r-1][c]->color != color) {
					myMoves.push({r-1,c});
				}
			}
			r=row;
			c=col;

// down
			if(r+1<8 && !b.isOccupied(r+1,c)) {
				myMoves.push({r+1,c});
			} else if(r+1<8 && b.isOccupied(r+1,c)) {
				if(b.board[r+1][c]->color != color) {
					myMoves.push({r+1,c});
				}
			}
			r=row;
			c=col;

// right
			if(c+1<8 && !b.isOccupied(r,c+1)) {
				myMoves.push({r,c+1});
			} else if(c+1<8 && b.isOccupied(r,c+1)) {
				if(b.board[r][c+1]->color != color) {
					myMoves.push({r,c+1});
				}
			}
			r=row;
			c=col;

// left
			if(c-1>=0 && !b.isOccupied(r,c-1)) {
				myMoves.push({r,c-1});
			} else if(c-1>=0 && b.isOccupied(r,c-1)) {
				if(b.board[r][c-1]->color != color) {
					myMoves.push({r,c-1});
				}
			}
			r=row;
			c=col;


// up and right
			if((r-1>=0 && c+1<8) && !b.isOccupied(r-1,c+1)) {
				myMoves.push({r-1,c+1});
			} else if((r-1>=0 && c+1<8) && b.isOccupied(r-1,c+1)) {
				if(b.board[r-1][c+1]->color != color) {
					myMoves.push({r-1,c+1});
				}
			}
			r=row;
			c=col;


// up and left
			if((r-1>=0 && c-1>=0) && !b.isOccupied(r-1,c-1)) {
				myMoves.push({r-1,c-1});
			} else if((r-1>=0 && c-1>=0) && b.isOccupied(r-1,c-1)) {
				if(b.board[r-1][c-1]->color != color) {
					myMoves.push({r-1,c-1});
				}
			}
			r=row;
			c=col;


// down and right
			if((r+1<8 && c+1<8) && !b.isOccupied(r+1,c+1)) {
				myMoves.push({r+1,c+1});
			} else if((r+1<8 && c+1<8) && b.isOccupied(r+1,c+1)) {
				if(b.board[r+1][c+1]->color != color) {
					myMoves.push({r+1,c+1});
				}
			}
			r=row;
			c=col;


// down and left
			if((r+1<8 && c-1>=0) && !b.isOccupied(r+1,c-1)) {
				myMoves.push({r+1,c-1});
			}
			if((r+1<8 && c-1>=0) && b.isOccupied(r+1,c-1)) {
				if(b.board[r+1][c-1]->color != color) {
					myMoves.push({r+1,c-1});
				}
			}
			r=row;
			c=col;
		}


		queue<Coordinate>& getmyMoves() {
			return myMoves;
		}

		void opposition(Board& b) {

// i represents row
// j represents column


			for(int i=0; i<8; i++) {
				for(int j=0; j<8; j++) {

					if (b.board[i][j] != nullptr && b.board[i][j]->color != color) {
						char pieceChar = b.board[i][j]->name[0];

						switch (pieceChar) {

							case 'P':
							case 'p': {
								Pawn* pawn = dynamic_cast<Pawn*>(b.board[i][j]);

								pawn->name = b.board[i][j]->name;
								pawn->color = b.board[i][j]->color;

								pawn->set(i, j, b); //Possible moves of pawn
								queue<Coordinate> moves = pawn->getforKing();
								while (!moves.empty()) {
									Opposition.push(moves.front());
									moves.pop();
								}
								break;
							}

							case 'H':
							case 'h': {
								Horse* horse = dynamic_cast<Horse*>(b.board[i][j]);

								horse->name = b.board[i][j]->name;
								horse->color = b.board[i][j]->color;

								horse->set(i, j, b); //Possible moves of horse
								queue<Coordinate> moves = horse->getforKing();
								while (!moves.empty()) {
									Opposition.push(moves.front());
									moves.pop();
								}
								break;
							}

							case 'B':
							case 'b': {
								Bishop* bishop = dynamic_cast<Bishop*>(b.board[i][j]);

								bishop->name = b.board[i][j]->name;
								bishop->color = b.board[i][j]->color;

								bishop->set(i, j, b); //Possible moves of bishop
								queue<Coordinate>& moves = bishop->getforCheck();
								while (!moves.empty()) {
									Opposition.push(moves.front());
									moves.pop();
								}
								break;
							}

							case 'R':
							case 'r': {
								Rook* rook = dynamic_cast<Rook*>(b.board[i][j]);

								rook->name = b.board[i][j]->name;
								rook->color = b.board[i][j]->color;

								rook->set(i, j, b); //Possible moves of rook
								queue<Coordinate>& moves = rook->getforCheck();
								while (!moves.empty()) {
									Opposition.push(moves.front());
									moves.pop();
								}
								break;
							}

							case 'Q':
							case 'q': {
								Queen* queen = dynamic_cast<Queen*>(b.board[i][j]);

								queen->name = b.board[i][j]->name;
								queen->color = b.board[i][j]->color;

								queen->set(i, j, b); //Possible moves of queen
								queue<Coordinate>& moves = queen->getforCheck();
								while (!moves.empty()) {
									Opposition.push(moves.front());
									moves.pop();
								}
								break;
							}

							case 'K':
							case 'k': {
								King* king = dynamic_cast<King*>(b.board[i][j]);

								king->name = b.board[i][j]->name;
								king->color = b.board[i][j]->color;

								king->set(i, j, b); //Possible moves of queen
								queue<Coordinate>& moves = king->getmyMoves();
								while (!moves.empty()) {
									Opposition.push(moves.front());
									moves.pop();
								}
								break;
							}
						}
					}
				}
			}
		}


		queue<Coordinate>& getOpposition() {
			return Opposition;
		}


		void filter() {
			queue<Coordinate>& moves=getmyMoves();
			queue<Coordinate>& opp=getOpposition();
			bool match = false;


			while(!moves.empty()) {
				Coordinate current=moves.front();
				moves.pop();
				queue<Coordinate>tempOpp = opp;

				while(!tempOpp.empty()) {
					Coordinate currentOpp=tempOpp.front();

					if((current.x==currentOpp.x) && (current.y==currentOpp.y)) {
						match = true;
						break;
					} else {
						tempOpp.pop();
					}
				}

				if(match==false) {
					final.push(current);
				}

				else {
					match=false;
				}

			}

		}


		queue<Coordinate>& getfinal() {
			return final;
		}


		void empty() {

			while(!Opposition.empty()) {
				Opposition.pop();
			}

			while(!myMoves.empty()) {
				myMoves.pop();
			}

			while(!final.empty()) {
				final.pop();
			}

		}


		bool Check(int row, int col) { // Checking if king is in check or not
			bool flag=false;
			queue<Coordinate>&temp = getOpposition();
			while(!temp.empty()) {
				Coordinate current=temp.front();
				temp.pop();
				if(current.x==row && current.y==col) {
					flag=true;
				}
			}
			return flag;
		}

};




bool CFC(Board& test, char currentPlayer) {  // CFC = Check for check

	char a;

	for(int i=0; i<8; i++) {
		for(int j=0; j<8; j++) {
			if(test.board[i][j] != nullptr && test.board[i][j]->color==currentPlayer) {
				a = test.board[i][j]->name[0];
				if(currentPlayer=='W') {
					if(a=='k') {

						King* king = dynamic_cast<King*>(test.board[i][j]);

						king->name = test.board[i][j]->name;
						king->color = test.board[i][j]->color;

						king->opposition(test);
						if(king->Check(i,j)) {
							king->empty();
							return true;
						} else {
							king->empty();
							return false;
						}
					}
				}

				else if(currentPlayer=='B') {
					if(a=='K') {

						King* king = dynamic_cast<King*>(test.board[i][j]);

						king->name = test.board[i][j]->name;
						king->color = test.board[i][j]->color;

						king->opposition(test);
						if(king->Check(i,j)) {
							king->empty();
							return true;
						} else {
							king->empty();
							return false;
						}
					}
				}
			}
		}
	}
	cout<<"Piece not found.";
	return false;
}




queue<Coordinate> checkBlock(Board& test, char color) {

	queue<Coordinate>myColour;

	for(int i=0; i<8; i++) {
		for(int j=0; j<8; j++) {

			if (test.board[i][j] != nullptr && test.board[i][j]->color == color) {
				char pieceChar = test.board[i][j]->name[0];

				switch (pieceChar) {

					case 'P':
					case 'p': {
						Pawn* pawn = dynamic_cast<Pawn*>(test.board[i][j]);

						pawn->name = test.board[i][j]->name;
						pawn->color = test.board[i][j]->color;

						pawn->set(i, j, test); //Possible moves of pawn
						queue<Coordinate>& moves = pawn->getmyMoves();
						while (!moves.empty()) {
							myColour.push(moves.front());
							moves.pop();
						}
						break;
					}

					case 'H':
					case 'h': {
						Horse* horse = dynamic_cast<Horse*>(test.board[i][j]);

						horse->name = test.board[i][j]->name;
						horse->color = test.board[i][j]->color;

						horse->set(i, j, test); //Possible moves of horse
						queue<Coordinate>& moves = horse->getmyMoves();
						while (!moves.empty()) {
							myColour.push(moves.front());
							moves.pop();
						}
						break;
					}

					case 'B':
					case 'b': {
						Bishop* bishop = dynamic_cast<Bishop*>(test.board[i][j]);

						bishop->name = test.board[i][j]->name;
						bishop->color = test.board[i][j]->color;

						bishop->set(i, j, test); //Possible moves of bishop
						queue<Coordinate>& moves = bishop->getmyMoves();
						while (!moves.empty()) {
							myColour.push(moves.front());
							moves.pop();
						}
						break;
					}

					case 'R':
					case 'r': {
						Rook* rook = dynamic_cast<Rook*>(test.board[i][j]);

						rook->name = test.board[i][j]->name;
						rook->color = test.board[i][j]->color;

						rook->set(i, j, test); //Possible moves of rook
						queue<Coordinate>& moves = rook->getmyMoves();
						while (!moves.empty()) {
							myColour.push(moves.front());
							moves.pop();
						}
						break;
					}

					case 'Q':
					case 'q': {
						Queen* queen = dynamic_cast<Queen*>(test.board[i][j]);

						queen->name = test.board[i][j]->name;
						queen->color = test.board[i][j]->color;

						queen->set(i, j, test); //Possible moves of queen
						queue<Coordinate>& moves = queen->getmyMoves();
						while (!moves.empty()) {
							myColour.push(moves.front());
							moves.pop();
						}
						break;
					}

				}
			}
		}
	}
	return myColour;
}







bool CFCH(Board test, char currentPlayer) {  // Check for Checkmate
	char a; // to store the first letter of the piece
	char color; // to store the colour of the king
	Pawn* SP=new Pawn('W',"SP");

	for(int i=0; i<8; i++) {
		for(int j=0; j<8; j++) {
			if(test.board[i][j] != nullptr && test.board[i][j]->color==currentPlayer) {
				a = test.board[i][j]->name[0];

				if(currentPlayer=='W') {
					if(a=='k') {
						King* king = dynamic_cast<King*>(test.board[i][j]);

						king->name = test.board[i][j]->name;
						king->color = test.board[i][j]->color;
						king->opposition(test);
						king->set(i, j, test);
						king->filter();
						queue<Coordinate> moves = king->getfinal();

						if(!moves.empty()) {  // king has some viable moves left
							return false;
						}

						else if(moves.empty()) {
							color = test.board[i][j]->color;
							queue<Coordinate>myColour= checkBlock(test,color);

							if(myColour.empty()) {
								return true;   // no other piece present
							}

							while(!myColour.empty()) {
								Coordinate current=myColour.front();
								myColour.pop();
								Piece* temp=test.board[current.x][current.y];
								test.board[current.x][current.y]=SP;
								if(!CFC(test,currentPlayer)) {
									test.board[current.x][current.y]=temp;
									return false;
								} else {
									test.board[current.x][current.y]=temp;
								}
							}
							return true;
						}
						return false;
					}
				}


				if(currentPlayer=='B') {
					if(a=='K') {

						King* king = dynamic_cast<King*>(test.board[i][j]);

						king->name = test.board[i][j]->name;
						king->color = test.board[i][j]->color;
						king->opposition(test);
						king->set(i, j, test);
						king->filter();
						queue<Coordinate> moves = king->getfinal();

						if(!moves.empty()) {  // king has some viable moves left
							return false;
						}

						if(moves.empty()) {
							color = test.board[i][j]->color;
							queue<Coordinate> myColour= checkBlock(test,color);

							if(myColour.empty()) {
								return true;
							}  // no other piece left

							while(!myColour.empty()) {
								Coordinate current=myColour.front();
								myColour.pop();
								Piece* temp=test.board[current.x][current.y];
								test.board[current.x][current.y]=SP;

								if(!CFC(test,currentPlayer)) {
									test.board[current.x][current.y]=temp;
									return false;
								} else {
									test.board[current.x][current.y]=temp;
								}
							}
							return true;
						}
						return false;
					}
				}

			}
		}
	}
	cout<<"No king found."<<endl;
	return true;

}



// Checking whether the selected piece exists or not
tuple<Piece*, int, int> movePieceinput(Board& test) {
	string a;
	cout<<"Enter piece you want to move: ";
	cin>>a;

	for(int i=0; i<8; i++) {
		for(int j=0; j<8; j++) {
			if(test.board[i][j] != nullptr && test.board[i][j]->name==a ) {
				return make_tuple(test.board[i][j], i, j);
			}
		}
	}
	cout << "Invalid piece selection!"<<endl;
	return make_tuple(nullptr, -1, -1);
}



tuple<Piece*,int, int> possibleMove(Piece* piece, Board* test,int x1,int y1) {  // current x and y coorindates of selected piece

	int x2,y2;    // coordinates of where you want to move
	bool flag=false; // for checking if the move of the piece matches

	cout<<"Enter co-ordinates of your move:"<<endl;
	cout<<"x : ";
	cin>>x2;
	cout<<"y : ";
	cin>>y2;

	if(x1==x2 && y1==y2) {
		return make_tuple(nullptr,-1, -1);
	}

	char pieceChar = piece->name[0];
	switch (pieceChar) {


		case 'P':
		case 'p': {
			Pawn* pawn = dynamic_cast<Pawn*>(piece);

			pawn->name = test->board[x1][y1]->name;
			pawn->color = test->board[x1][y1]->color;

			if (pawn != nullptr) {
				// Handle pawn moves
				pawn->set(x1, y1, *test); //Possible moves of pawn
				queue<Coordinate> moves = pawn->getmyMoves();
				pawn->empty();
				while (!moves.empty()) {
					Coordinate current=moves.front();

					if(current.x==x2 && current.y==y2) {
						flag=true;
					}
					moves.pop();
				}
			}
			break;
		}



		case 'H':
		case 'h': {
			Horse* horse = dynamic_cast<Horse*>(piece);

			horse->name = test->board[x1][y1]->name;
			horse->color = test->board[x1][y1]->color;

			if (horse != nullptr) {
				// Handle horse moves
				horse->set(x1, y1, *test); //Possible moves of horse
				queue<Coordinate> moves = horse->getmyMoves();
				horse->empty();
				while (!moves.empty()) {
					Coordinate current=moves.front();

					if(current.x==x2 && current.y==y2) {
						flag=true;
					}
					moves.pop();
				}
			}
			break;
		}



		case 'B':
		case 'b': {
			Bishop* bishop = dynamic_cast<Bishop*>(piece);

			bishop->name = test->board[x1][y1]->name;
			bishop->color = test->board[x1][y1]->color;

			if (bishop != nullptr) {
				// Handle bishop moves
				bishop->set(x1, y1, *test); //Possible moves of bishop
				queue<Coordinate> moves = bishop->getmyMoves();
				bishop->empty();
				while (!moves.empty()) {
					Coordinate current=moves.front();

					if(current.x==x2 && current.y==y2) {
						flag=true;
					}
					moves.pop();
				}
			}
			break;
		}


		case 'R':
		case 'r': {
			Rook* rook = dynamic_cast<Rook*>(piece);

			rook->name = test->board[x1][y1]->name;
			rook->color = test->board[x1][y1]->color;

			if (rook != nullptr) {
				// Handle rook moves
				rook->set(x1, y1, *test); //Possible moves of rook
				queue<Coordinate> moves = rook->getmyMoves();
				rook->empty();
				while (!moves.empty()) {
					Coordinate current=moves.front();

					if(current.x==x2 && current.y==y2) {
						flag=true;
					}
					moves.pop();
				}
			}
			break;
		}


		case 'Q':
		case 'q': {
			Queen* queen = dynamic_cast<Queen*>(piece);

			queen->name = test->board[x1][y1]->name;
			queen->color = test->board[x1][y1]->color;

			if (queen != nullptr) {
				// Handle queen moves
				queen->set(x1, y1, *test); //Possible moves of queen
				queue<Coordinate> moves = queen->getmyMoves();
				queen->empty();
				while (!moves.empty()) {
					Coordinate current=moves.front();

					if(current.x==x2 && current.y==y2) {
						flag=true;
					}
					moves.pop();
				}
			}
			break;
		}

		case 'K':
		case 'k': {


			King* king = dynamic_cast<King*>(piece);

			king->name = test->board[x1][y1]->name;
			king->color = test->board[x1][y1]->color;

			if (king != nullptr) {

				// Handle king moves
				king->opposition(*test);
				king->set(x1, y1, *test);
				king->filter();
				queue<Coordinate> moves = king->getfinal();
				king->empty();

				while (!moves.empty()) {
					Coordinate current=moves.front();
					if(current.x==x2 && current.y==y2) {
						flag=true;
					}
					moves.pop();
				}
			}
			break;
		}
	}

	if(flag==true) {
		return make_tuple(piece, x2, y2);
	} else {
		return make_tuple(nullptr,-1, -1);
	}
}


bool setpieces(Board& test,char currentPlayer) {

	Piece* selectedPiece;
	int x1,y1; // current coordinates
	int x2,y2; // New coordinates
	Piece* temp; // to store the board piece before moving
	bool correct=false;

	while(correct==false) {
		if(CFCH(test,currentPlayer)) {
			cout<<"Checkmate."<<endl;
			return true;
		}

		tie(selectedPiece, x1, y1) = movePieceinput(test);

		if(selectedPiece != nullptr) {
			if (selectedPiece->color != currentPlayer) {
				cout << "Incorrect color chosen. Select a piece of your own color." << endl;
			}

			else {
				tie(selectedPiece, x2, y2) = possibleMove(selectedPiece, &test, x1, y1);


				if (selectedPiece != nullptr) {
					temp=test.board[x2][y2];
					test.board[x2][y2]=test.board[x1][y1];
					test.board[x1][y1]=nullptr;

// checking if the move prevents any possible check
					if(CFC(test,currentPlayer)) {
						test.board[x1][y1]=test.board[x2][y2];
						test.board[x2][y2]=temp;
						cout<<"Incorrect Move."<<endl;
					} else {
						correct=true;
					}
				}

				else {
					cout<<"Incorrect move!"<<endl;
				}

			}
		} else {}

	}

	cout<<endl;

	cout << "      0  1  2  3  4  5  6  7" << endl;
	cout << "------------------------------" << endl;
	for(int i=0; i<8; i++) {
		cout << "[" << i << "]  ";
		for(int j=0; j<8; j++) {
			if(test.board[i][j]==nullptr) {
				cout<<" 0 ";
			} else {
				cout<<test.board[i][j]->name;

				cout<<" ";
			}
		}
		cout<<endl;
	}

	return false;
}


void defaultboard(Board& test) {

	King* K1=new King('B',"K1");
	King* k1=new King('W',"k1");

	Queen* Q1=new Queen('B',"Q1");
	Queen* q1=new Queen('W',"q1");

	Horse* H1=new Horse('B',"H1");
	Horse* H2=new Horse('B',"H2");
	Horse* h1=new Horse('W',"h1");
	Horse* h2=new Horse('W',"h2");

	Rook* R1=new Rook('B',"R1");
	Rook* R2=new Rook('B',"R2");
	Rook* r1=new Rook('W',"r1");
	Rook* r2=new Rook('W',"r2");

	Bishop* B1=new Bishop('B',"B1");
	Bishop* B2=new Bishop('B',"B2");
	Bishop* b1=new Bishop('W',"b1");
	Bishop* b2=new Bishop('W',"b2");

	Pawn* P1=new Pawn('B',"P1");
	Pawn* P2=new Pawn('B',"P2");
	Pawn* P3=new Pawn('B',"P3");
	Pawn* P4=new Pawn('B',"P4");
	Pawn* P5=new Pawn('B',"P5");
	Pawn* P6=new Pawn('B',"P6");
	Pawn* P7=new Pawn('B',"P7");
	Pawn* P8=new Pawn('B',"P8");

	Pawn* p1=new Pawn('W',"p1");
	Pawn* p2=new Pawn('W',"p2");
	Pawn* p3=new Pawn('W',"p3");
	Pawn* p4=new Pawn('W',"p4");
	Pawn* p5=new Pawn('W',"p5");
	Pawn* p6=new Pawn('W',"p6");
	Pawn* p7=new Pawn('W',"p7");
	Pawn* p8=new Pawn('W',"p8");

	test.board[7][4]=K1;
	test.board[0][3]=k1;

	test.board[7][3]=Q1;
	test.board[0][4]=q1;

	test.board[7][0]=R1;
	test.board[7][7]=R2;
	test.board[0][0]=r1;
	test.board[0][7]=r2;

	test.board[7][1]=H1;
	test.board[7][6]=H2;
	test.board[0][1]=h1;
	test.board[0][6]=h2;

	test.board[7][2]=B1;
	test.board[7][5]=B2;
	test.board[0][2]=b1;
	test.board[0][5]=b2;

	test.board[6][0]=P1;
	test.board[6][1]=P2;
	test.board[6][2]=P3;
	test.board[6][3]=P4;
	test.board[6][4]=P5;
	test.board[6][5]=P6;
	test.board[6][6]=P7;
	test.board[6][7]=P8;

	test.board[1][0]=p1;
	test.board[1][1]=p2;
	test.board[1][2]=p3;
	test.board[1][3]=p4;
	test.board[1][4]=p5;
	test.board[1][5]=p6;
	test.board[1][6]=p7;
	test.board[1][7]=p8;


	cout << "      0  1  2  3  4  5  6  7" << endl;
	cout << "------------------------------" << endl;
	for(int i=0; i<8; i++) {
		cout << "[" << i << "]  ";
		for(int j=0; j<8; j++) {
			if(test.board[i][j]==nullptr) {
				cout<<" 0 ";
			} else {
				cout<<test.board[i][j]->name;

				cout<<" ";
			}
		}
		cout<<endl;
	}

}



void gamestate(Board& test) {

	cout<<"Input instructions:-"<<endl;
	cout<<"Capital letters : Black pieces"<<endl;
	cout<<"Small letters : White pieces"<<endl;
	cout<<"x-coordinate : Row"<<endl;
	cout<<"y-coordinate : Column"<<endl<<endl<<endl;


	char currentPlayer='W';
	bool endgame=false;

	defaultboard(test);
	cout<<endl;
	cout<<"White's turn:"<<endl;

	while(!endgame) {
		endgame=setpieces(test,currentPlayer);
		if(currentPlayer=='W') {
			currentPlayer ='B';
			if(endgame) {
				break;
			}
			cout<<endl;
			cout<<"Black's turn:"<<endl;
		} else {
			currentPlayer = 'W';
			if(endgame) {
				break;
			}
			cout<<endl;
			cout<<"White's turn:"<<endl;
		}

	}
}


int main() {
	Board test;
	gamestate(test);
}