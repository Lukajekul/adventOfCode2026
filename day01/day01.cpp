#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

std::vector<int> IDs;
std::vector<int> order;
string myText;
ifstream MyReadFile("input.txt");

// FIRST PART

int main () {
    int first = 0;
    int second = 0;
    int third = 0;

    while (getline (MyReadFile, myText)) {
        IDs.push_back(stoi(myText));
    }
    MyReadFile.close();

    order.resize(IDs.size(), 0);
    
    for (int i = 0; i < (int)IDs.size(); i++) {
        order[IDs[i]] ++;
    }
    for (int i = 0; i < (int)order.size(); i++) {
        if (order[i] > order[first]) {
            third = second;
            second = first;
            first = i;
        }
        else if (order[i] > order[second]) {
            third = second;
            second = i;
        }
        else if (order[i] > order[third]) {
            third = i;
        }
    }
    cout << first * second * third;
    std::cout << "\n";

// SECOND PART

    int last1 = third;
    int last2 = second;
    int last3 = first;

    for (int i = 0; i < (int)order.size(); i++) {
    if (order[i] < order[last1] && order[i] > 0) {
        last3 = last2;
        last2 = last1;
        last1 = i;
        }
    else if (order[i] < order[last2] && order[i] > 0) {
        last3 = last2;
        last2 = i;
        }
    else if (order[i] < order[last3] && order[i] > 0) {
        last3 = i;
        }
    }
    cout << last1 * last2 * last3;

}