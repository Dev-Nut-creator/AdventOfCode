



#include <map>
#include <vector>
#include<fstream>

#include <iostream>
#include<algorithm>
//sort based on distance

//possible instructions. i love maps
std::map<char, int> instructions =
{
	{'r',1},
	{'o',2},
	{'y',3},
	{'g',4},
	{'b',5},
	{'v',6},

};


auto Compare(char& _a ,char& _b) -> bool
{
	//query the map for instructions value
	if (instructions[_a] > instructions[_b])
		return true;

	return false;
}

auto Sort(std::vector<char>& _toSort) -> void
{
	//sort the input using the comparator
	std::sort(_toSort.begin(), _toSort.end(), Compare);
}

auto main() -> int {

	bool enableSort = true;
	//parse the input
	std::vector<char> input;
	std::fstream data("data.txt");
	char temp;
	while (data >> temp) {

		std::cout << "Loading Instruction : " << temp << std::endl;
		input.emplace_back(temp);
	}

	//sort if needed
	if (enableSort)
		Sort(input);

	//print the input to make sure its correct
	std::cout << "Instructions: " << std::endl;
	for (auto& it : input) {

		std::cout << it << std::endl;
	}
	std::cout << "/////////" << std::endl;

	//runs the program
	//start on largest distance
	int totalDistance = 0;
	int end = instructions['v'];
	int currentPoint = instructions['v'];

	for (auto& it : input) {
		if(instructions.contains(it))
		{
			int instruction = instructions[it];
			//otherwise just normal distance
			if (instruction > currentPoint) {
				totalDistance += instruction- currentPoint;
			}
			//if new point is behind, get to the end instruction and then add the destination instruction. allows wrap around
			else if (instruction <= currentPoint) {
				totalDistance +=  end - currentPoint + instruction;
			}
			
			currentPoint = instructions[it];
			
		}
	}

	std::cout << "Total Distance covered by Robot : " << totalDistance << std::endl;

	return 0;
}