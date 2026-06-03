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

struct openingStruct {
	std::string choice;
	std::vector<int> diffVector;
};

class tts{

private:
	std::string fileName;

public:
	tts(std::string fileName) : fileName(fileName) {}
	
	int repetition;
	int pause;
	int choiceLevel;
	std::string line;

	openingStruct fileOpening() {
		openingStruct output;
		std::cout << "select a difficulty level? (y/n)";
		std::cin >> output.choice;

		std::ofstream textFile("phrases.txt");
		std::ifstream file(fileName);

		while (std::getline(file, line)) {
			std::istringstream iss(line);
			std::string chinese, translation, levelString;
			std::getline(iss, chinese, ',');
			std::getline(iss, translation, ',');
			std::getline(iss, levelString);
			levelString = trim(levelString);
			int setLevel = std::stoi(levelString, 0);
			output.diffVector.emplace_back(setLevel);
		}
		return output;
	};	

	void fileWriting() {
		openingStruct output = fileOpening();
		int maxLevel = *std::max_element(output.diffVector.begin(), output.diffVector.end());
		int minLevel = *std::min_element(output.diffVector.begin(), output.diffVector.end());
		
		if (output.choice == "y") {
			std::cout << "difficulty level (" << minLevel << "/" << maxLevel << ") :";
			std::cin >> choiceLevel;
		}

		while (output.choice != "n" && output.choice != "y") {
			std::cout << "error! select between (y/n)" << "\n";
			openingStruct output = fileOpening();
			if (output.choice == "y") {
				std::cout << "difficulty level (" << minLevel << "/" << maxLevel << ") :";
				std::cin >> choiceLevel;
			}	
		}

		std::cout << "phrase repetition: ";
		std::cin >> repetition;
		std::cout << "pause between phrases: ";
		std::cin >> pause;

		std::ofstream textFile("phrases.txt");
		std::ifstream file(fileName);
		std::vector<int> diffVector;

		while (std::getline(file, line)) {
			std::istringstream iss(line);
			std::string chinese, translation, levelString;
			std::getline(iss, chinese, ',');
			std::getline(iss, translation, ',');
			std::getline(iss, levelString);
			int setLevel = std::stoi(levelString, 0);
			int i;
			if (output.choice == "y") {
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
	};
};
	
int main() {

	tts output("phrases.csv");
	output.fileWriting();
	
	return 0;
}