#include "CreditScore.h"
#include <iostream>
#include <stdexcept>

CreditScore::CreditScore(int s) : score(s) {
    if (s == 5 || s < 2 || s > 6) {
        throw invalid_argument("Credit score must be between 2 and 6, excluding 5");
    }
    dateObtained = time(nullptr);
}

int CreditScore::getScore() const {
    return score;
}

time_t CreditScore::getDate() const {
    return dateObtained;
}

void CreditScore::display() const {
    string dateStr = ctime(&dateObtained);
    dateStr.pop_back(); // Remove newline character
    cout << "Score: " << score << ", Date: " << dateStr << endl;
}

string CreditScore::serialize() const {
    return to_string(score) + "," + to_string(dateObtained);
}

CreditScore CreditScore::deserialize(const string& data) {
    size_t pos = data.find(',');
    int score = stoi(data.substr(0, pos));
    time_t date = stoll(data.substr(pos + 1));
    CreditScore cs(score);
    // Override the auto-generated date with the stored one
    cs.dateObtained = date;
    return cs;
}
