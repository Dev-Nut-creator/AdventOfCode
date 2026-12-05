#include <iostream>

#include <fstream>

#include <vector>

#include <map>

#include <algorithm>

bool compare(std::pair<int, int>& _a, std::pair<int, int>& _b)
{
	return _a.second > _b.second;
}

std::vector<std::pair<int, int>> sort(std::map<int, int>& _data)
{
	//copy map elements into vector and sort them
	std::vector<std::pair<int, int>> vec;

	for (auto& it : _data)
	{
		vec.push_back(it);
	}

	std::sort(vec.begin(), vec.end(), compare);


	return vec;

}


int main() 
{

	std::ifstream in("data.txt");

	std::vector<int> data;
	
	
	int temp = 0;
	while (in >> temp) 
	{
		data.push_back(temp);
	}

	//maps key to how many times key was in vector of data
	std::map<int, int> occurrence;

	for (auto& it : data) 
	{
		occurrence[it] += 1;
	}

	//sort the map
	std::vector<std::pair<int, int>> sortedData = sort(occurrence);


	//print the sorted vector
	for (auto& it : sortedData)
	{
		std::cout << it.first << " | " << it.second << std::endl;
	}
	
	//print the final answer
	int finalVal = 0;

	finalVal = sortedData[0].first * sortedData[1].first * sortedData[2].first;


	std::cout << "3 Most occurring IDS multiplied gives : " << finalVal << std::endl;

	std::reverse(sortedData.begin(), sortedData.end());

	int lowestValue = 0;

	lowestValue = sortedData[0].first * sortedData[1].first * sortedData[2].first;


	std::cout << "3 Least occurring IDS multiplied gives : " << lowestValue << std::endl;



	return 0;
}


