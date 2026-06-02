#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include <algorithm>

std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\n\r\f\v");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r\f\v");
    return str.substr(first, last - first + 1);
}

std::string choiceFunc() {
	std::string choice;
	std::cout << "select a difficulty level?(y/n)";
	std::cin >> choice;
	return choice;
}

int main() {
	std::string fileName = "phrases.csv";
	std::ofstream textFile("phrases.txt");
	std::ifstream file(fileName);
	std::string line;
	std::string ch;
	ch = choiceFunc();
	int repetition;
	int pause;
	int choiceLevel;

	std::vector<int> difficultyVector;
	while (std::getline(file, line)) {
		std::istringstream iss(line);
		std::string chinese, translation, levelString;
		std::getline(iss, chinese, ',');
		std::getline(iss, translation, ',');
		std::getline(iss, levelString);
		levelString = trim(levelString);
		int setLevel;
		setLevel = std::stoi(levelString, 0);
		difficultyVector.emplace_back(setLevel);
	}

	int maxLevel = *std::max_element(difficultyVector.begin(), difficultyVector.end());
	int minLevel = *std::min_element(difficultyVector.begin(), difficultyVector.end());

	if (ch == "y") {
		std::cout << "difficulty level (" << minLevel << "/" << maxLevel << ") :";
		std::cin >> choiceLevel;
	}

	while (ch != "n" && ch != "y") {
		std::cout << "error! select between (y/n)" << "\n";
		ch = choiceFunc();
		if (ch == "y") {
			std::cout << "difficulty level (" << minLevel << "/" << maxLevel << ") :";
			std::cin >> choiceLevel;
		}
	}

	std::cout << "phrase repetition: ";
	std::cin >> repetition;
	std::cout << "pause between phrases: ";
	std::cin >> pause;

	file.close();          
    file.open(fileName);

	while (std::getline(file, line)) {
		std::istringstream iss(line);
		std::string chinese, translation, levelString;
		std::getline(iss, chinese, ',');
		std::getline(iss, translation, ',');
		std::getline(iss, levelString);
		levelString = trim(levelString);
		int setLevel;
		int i;
		setLevel = std::stoi(levelString, 0);
		if (ch == "y") {
			if (setLevel == choiceLevel) {
				for (i=0; i<repetition; i++){
					textFile << chinese << std::endl;
					std::string text1 = R"(<break time=")";
					std::string text2 = R"(s"/>)";
					textFile << text1 << pause << text2 << std::endl;
				}	
			}
		}
		else {
			for (i=0; i<repetition; i++){
				textFile << chinese << std::endl;
				std::string text1 = R"(<break time=")";
				std::string text2 = R"(s"/>)";
				textFile << text1 << pause << text2 << std::endl;
			}
		}			
	}
	return 0;
}