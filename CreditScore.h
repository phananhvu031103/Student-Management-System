#ifndef CREDIT_SCORE_H
#define CREDIT_SCORE_H

#include <string>
#include <ctime>
using namespace std;

class CreditScore {
private:
    int score;
    time_t dateObtained;

public:
    CreditScore(int s);

    int getScore() const;
    time_t getDate() const;

    void display() const;

    string serialize() const;
    static CreditScore deserialize(const string& data);
};

#endif // CREDIT_SCORE_H
