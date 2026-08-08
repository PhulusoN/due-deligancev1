#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

vector<string> split(const string &text, char delimiter)
{
    vector<string> tokens;
    stringstream ss(text);
    string token;
    while (getline(ss, token, delimiter))
    {
        tokens.push_back(token);
    }
    return tokens;
}

void searchPhrase(const vector<string> &lines, const string &searchedPhrase)
{
    bool foundAny = false;

    for (int lineNum = 0; lineNum < lines.size(); lineNum++)
    {
        if (lines[lineNum].find(searchedPhrase) != string::npos)
        {
            foundAny = true;
        }
    }

    if (foundAny)
    {
        cout << "\"" << searchedPhrase << "\" is present." << endl;
    }
    else
    {
        cout << "\"" << searchedPhrase << "\" not found." << endl;
    }
}

int main()
{
    // words im looking for in the paragraph
    vector<string> wordsToLookFor = {
        "amended from time to time",
        "including but not limited to",
        "class waiver",
        "automatic renewal"};

    // users  paragraph
    string document = "";
    string line;

    cout << "Enter your paragraph line by line." << endl;
    cout << "Type END on its own line when you're finished:" << endl;

    while (getline(cin, line))
    {
        if (line == "END")
            break;
        document += line + "\n";
    }

    vector<string> lines = split(document, '\n');

    // checks for the words on  the paragraph automatically
    cout << endl;
    for (int w = 0; w < wordsToLookFor.size(); w++)
    {
        searchPhrase(lines, wordsToLookFor[w]);
    }

    return 0;
}