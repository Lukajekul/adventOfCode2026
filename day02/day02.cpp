#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>

using namespace std;

string myText;
string command = "";
string seq = "roygbv";
ifstream MyReadFile("input.txt");
int steps = 0;
int pointer = 0;
int seqln = seq.length();

int tostep;
int fromstep;

struct indStep {
    int ind;
    int step;
};


indStep findBestStep(int index, string seq, string used) {
    indStep result;
    result.step = 0;
    string dualString = seq + seq + "r";
    for (int i = 0; i < (int) seq.length(); i++) {
        if (i > index && used.find(seq[i]) == std::string::npos && result.step < i - index) {
            result.step = i - index;
            result.ind = i;
        }
        else if ( i < index && used.find(seq[i]) == std::string::npos && result.step < i + 6 - index) {
            result.step = i + 6 - index;
            result.ind = i;
        }
        else if (i == index && used.find(seq[i]) == std::string::npos) {
            result.step = 6;
            result.ind = i;
        }
    }
    return result;
}

int main() {
    while (getline (MyReadFile, myText)) {
        command += myText;
    }
    MyReadFile.close();
    
    // PART ONE
    for (int i = 0; i < (int) command.length()-1; i++) {
        if (i == 0) {
            fromstep = 0;
            tostep = seq.find(command[i+1]);
        }
        else {
            fromstep = seq.find(command[i]);
            tostep = seq.find(command[i+1]);    
        }
        if (tostep > fromstep) {
            steps += tostep - fromstep;
        }
        else if (tostep < fromstep) {
            steps += (tostep + 6) - fromstep;
        }
        else {
            steps += seqln;
        }
    }
    cout << steps;
    cout << "\n";

    
    // PART TWO
    int lenghts[6] = {
        count(command.begin(), command.end(), 'r'),
        count(command.begin(), command.end(), 'o'),
        count(command.begin(), command.end(), 'y'),
        count(command.begin(), command.end(), 'g'),
        count(command.begin(), command.end(), 'b'),
        count(command.begin(), command.end(), 'v')
    };

    int stepsCount = 0;
    string used = "";
    int index = 0;
    index = 0;

    if (lenghts[0] == 0) {used += "r";}
    if (lenghts[1] == 0) {used += "o";}
    if (lenghts[2] == 0) {used += "y";}
    if (lenghts[3] == 0) {used += "g";}
    if (lenghts[4] == 0) {used += "b";}
    if (lenghts[5] == 0) {used += "v";}

    while (lenghts[0] > 0 || lenghts[1] > 0 || lenghts[2] > 0 || lenghts[3] > 0 || lenghts[4] > 0 || lenghts[5] > 0) {
        indStep ist = findBestStep(index, seq, used);
        stepsCount += ist.step;
        lenghts[ist.ind]--;
        if (lenghts[ist.ind] == 0) {
            used += seq[ist.ind];
        }
        index = ist.ind;
    }    
    cout << stepsCount;
}