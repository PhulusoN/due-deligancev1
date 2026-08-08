#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

vector<string> splitIntoParagraphs(const string& text) {
    vector<string> paragraphs;
    stringstream ss(text);
    string line;
    string currentParagraph = "";

    while (getline(ss, line)) {
        if (line == "") {
            if (currentParagraph != "") {
                paragraphs.push_back(currentParagraph);
                currentParagraph = "";
            }
        } else {
            currentParagraph += line + " ";
        }
    }

    if (currentParagraph != "") {
        paragraphs.push_back(currentParagraph);
    }

    return paragraphs;
}

void searchPhrase(const vector<string>& paragraphs, const string& searchedPhrase) {
    bool foundAny = false;

    for (int p = 0; p < paragraphs.size(); p++) {
        if (paragraphs[p].find(searchedPhrase) != string::npos) {
            cout << "\"" << searchedPhrase << "\" found in paragraph " << (p + 1) << endl;
            foundAny = true;
        }
    }

    if (!foundAny) {
        cout << "\"" << searchedPhrase << "\" not found." << endl;
    }
}

int main() { //words im looking for on the paragraph 
    vector<string> wordsToLookFor = {
          "amended from time to time",
        "including but not limited to",
        "class waiver",
        "automatic renewal"
    };

    // telling users where to put in their paragraphs 
    cout << "Enter your text line by line." << endl;
    cout << "Press Enter on a blank line to separate paragraphs (this is detected automatically)." << endl;
    cout << "Type END on its own line when you're finished:" << endl;

    string wholeText = "";
    string line;
    while (getline(cin, line)) {
        if (line == "END") break;
        wholeText += line + "\n";
    }

    vector<string> paragraphs = splitIntoParagraphs(wholeText);

    cout << endl;
    for (int w = 0; w < wordsToLookFor.size(); w++) {
        searchPhrase(paragraphs, wordsToLookFor[w]);
    }

    return 0;
}
