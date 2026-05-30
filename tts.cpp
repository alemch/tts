#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include <iomanip>

int main() {
	std::string fileName = "phrases.csv";
	std::ofstream textFile("phrases.txt");
	std::ifstream file(fileName);
	std::string line;
	int repetition;
	int pause;
	std::cout << "phrase repetition: ";
	std::cin >> repetition;
	std::cout << "pause between phrases: ";
	std::cin >> pause;
	while (std::getline(file, line)) {
		std::istringstream iss(line);
		std::string chinese;
		std::getline(iss, chinese, ',');
		int i;
		for (i=0; i<repetition; i++){
			textFile << chinese << std::endl;
			std::string text1 = R"(<break time=")";
			std::string text2 = R"(s"/>)";
			textFile << text1 << pause << text2 << std::endl;
		}		
	}
	return 0;
}