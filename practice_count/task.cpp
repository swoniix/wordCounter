#include <iostream>
#include <string>
#include <fstream>
using namespace std;
class WordCounter {

	int charCount;
	int wordCount;
	int lineCount;

public:

	WordCounter() = default;
	WordCounter(int cc, int wc, int lc) {
		charCount = cc;
		wordCount = wc;
		lineCount = lc;
	}
	void readFile(string filename) {
		ifstream file(filename);
		if (!file.is_open()) {
			cout << "error";
		}
		string line;
		while (getline(file,line)) {
			lineCount++;
			charCount += line.length() + 1;
			bool inWord = false;
			for (char c : line) {
				if (c != ' ' && c != '\t') {
					if (!inWord) {
						wordCount++;
						inWord = true;
					}
				}
				else{
					inWord = false;
				}
			}
		}
	}
	void save(string filename) {
		ofstream file(filename);
		file << "Char count: " << charCount << endl;
		file << "Word count: " << wordCount << endl;
		file << "Line count: " << lineCount << endl;

		file.close();
	}
};
int main() {
	WordCounter counter;
	counter.readFile("input.txt");
	counter.save("result.txt");
}