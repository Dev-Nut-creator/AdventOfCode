
#include <iostream>
#include<vector>

#include <map>>
#include <algorithm>

#include <fstream>
#include <sstream>

#include <filesystem>

#include <unordered_map>
#include <array>
struct Int2 {
	int x = 0;
	int y = 0;

	char symbol = ' ';

	Int2 operator - (const Int2& _a) const
	{
		return { x - _a.x,y - _a.y };
	}
	Int2 operator + (const Int2& _a) const
	{
		return { x + _a.x,y + _a.y };
	}
	//returns squared magnitude
	auto magnitude() -> int {
		return (x * x) + (y * y);
	}
	//vector dot product
	auto dot(const Int2& _a) -> int {
		return (x * _a.x) + (y * _a.y);
	}

	//normalise
	auto normalise() -> Int2 {

		int mag = magnitude();

		if (mag == 0)
			return{0,0};

		Int2 ret;

		ret.x = x == 0 ? (x / mag) : 0;
		ret.y = y == 0 ? (y / mag) : 0;
		
		return ret;
	}

};



struct Square {

	Int2 a;
	Int2 b;
	Int2 c;
	Int2 d;
};

//stores a coord for each symbol based on positioning in the text file and also the symbol at that location.
std::vector<Int2> grid;



auto CheckIsSquare(const Int2& _a, const Int2& _b, const Int2& _c, const Int2& _d) -> bool
{
	
	/*
			 a - - - - b
			  |		  |
			  |		  |
			  |		  |
			 c - - - - d	 
	*/
	Int2 A1;
	Int2 B1;

	A1 = _b - _a;
	B1 = _d - _b;

	//find diagonal.

	Int2 diag = B1 - A1;

	//if diag x = A1.y and diag x = B1.y then we have a square.
	//all boxes are the same orientation so all corners are guranteed to be aligned to one another

	if (diag.x == A1.y && diag.y == A1.x)
		return true;
	return false;
}

int main() {

	//good ol ifstream
	std::fstream input("data.txt");
	//std::fstream input("test.txt");



	std::string lineData = "";

	size_t lineLength = 0;
	size_t gridHeight = 0;
	int currentY = 0;
	Int2 coord;
	while(std::getline(input, lineData))
	{
		lineLength = lineData.length();
		//scan the file. plot a coordinate location for each # symbol found
		for (size_t i = 0; i < lineLength; ++i) {

			//generate the point and get the character at that point. then record it
			coord.x = i;
			coord.y = currentY;
			coord.symbol = lineData[i];
			grid.emplace_back(coord);
		}
		currentY++;
	}

	gridHeight = currentY;



	int numSquares = 0;

	//stop at each # symbol
	//take a current # over te entire grid
	//if 3 other #'s are both parrallel and perpendicular then a square is formed
	//define and record the square so we can prevent duplicates.

	bool noSquares = false;

	int currentLine = 0;
	int cornersFound = 0;
		
	for (size_t  i = 0; i < grid.size(); ++i) 
	{
		if (grid[i].symbol == '#')
		{
			Int2 tl;
			Int2 bl;
			Int2 tr;
			Int2 br;
			//find another on a new line
			tl = grid[i];

			//check y values
			int index = i + (lineLength);
			bool found = false;

			Int2 current;

			if (index < grid.size())
				//current = grid[index];

			while (index < grid.size())
			{
				//keep offsetting y until # found
				if (current.symbol == '#') 
				{
					bl = current;
					found = true;
					break;
				}

				current  = grid[index];
				index += (lineLength);	
			}

			if (found) 
			{
				//have top left and bottom left corner.
				//for square. Width and height must be same. so offset along x by height from both corners
				int height = bl.y - tl.y;
				//find along grid x using height
				//quick check for end # at end of row

				if (((i % lineLength)) + height >= (lineLength))
					continue;

				tr = grid[i + height];
				br = grid[(index - lineLength) + height];

				std::cout << "TL " << tl.x << " x | " << tl.y << " y ." << std::endl;
				std::cout << "bL " << bl.x << " x | " << bl.y << " y ." << std::endl;
				std::cout << "tr " << tr.x << " x | " << tr.y << " y ." << std::endl;
				std::cout << "br " << br.x << " x | " << br.y << " y ." << std::endl;
				std::cout <<"/////" << std::endl;


				//if we find #'s here then square found
				if (tr.symbol == '#' && br.symbol == '#') 
				{
					numSquares++;
				}

			}
		}
	}


	
	std::cout << "Number of Sqaures : " << numSquares << std::endl;





	return 0;
}