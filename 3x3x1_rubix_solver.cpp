#include <iostream>
#include <cstdlib>
#include <vector>
#include <set>
#include <unordered_set>
#include <unordered_map>
#include <functional>

using namespace std;
using ssType = unordered_map<string, vector<pair<string, string>>>;

// Constants
const int STATE_SIZE = 12;
const int OPERATOR_COUNT = 4;
const int indSize = 5;
int baseInd[indSize] = { 0, 1, 2, 3, 4 };
string moves[] = { "U2", "R2", "D2", "L2" };
enum Moves { U, R, D, L };
string G0 = "OB0BR0RG0GO0";

// Variable for moves
int IND[4][indSize];

// Helping variable
string temp(STATE_SIZE, ' ');

// Functions
static void initIND();
string changeState(string state, int indRow);
string shuffleState(string state, int seed, int steps, bool show = false);
string stateToStr(string state);
static void printStateSpace(ssType stateSpace);
static void printOperators();
bool isTarget(string state);

static int h1(string state);
static int h2(string state);
static int h3(string state);
struct StateNode;
struct StateNodeHash;
vector<string> A_search(ssType stateSpace, string from, string to, function<int(string)> h, bool show = false);


int main()
{
    initIND();

    cout << "Operators usage:" << endl;
    printOperators();
    cout << endl;

    cout << "Ititial state: " << stateToStr(G0) << endl;
    string S0 = shuffleState(G0, 7, 20);
    cout << "Starting state: " << stateToStr(S0) << endl << endl;


    // Init for state space building
    unordered_set<string> toDiscover;
    toDiscover.insert(S0);
    unordered_set<string> discovered;
    ssType stateSpace;
    string current;
    string currentChild;

    cout << "State space is building..." << endl;
    while (!toDiscover.empty()) {
        current = *toDiscover.begin();
        toDiscover.erase(toDiscover.begin());

        for (int i = 0; i < OPERATOR_COUNT; i++) {
            currentChild = changeState(current, i);
            if (!discovered.contains(currentChild)) {
                if (!isTarget(currentChild))
                    toDiscover.insert(currentChild);
            }
            stateSpace[current].push_back({ moves[i], currentChild });
        }

        discovered.insert(current);
    }
    cout << "Total states: " << stateSpace.size() << endl << endl;


    cout << "Starting search..." << endl;
    vector<string> res = A_search(stateSpace, S0, G0, h1, true);
    cout << "Starting search..." << endl;
    A_search(stateSpace, S0, G0, h2);
    cout << "Starting search..." << endl;
    A_search(stateSpace, S0, G0, h3);

    cout << "Expanded path: " << endl;
    for (int i = 0; i < res.size() - 1; i += 2)
        cout << " " << res[i + 1] << "(" << stateToStr(res[i]) << ") = " << stateToStr(res[i + 2]) << endl;

    cout << endl << "Short path:" << endl << " G0 = ";
    for (int i = res.size() - 2; i > 0; i -= 2)
        cout << res[i] << "(";
    cout << res[0];
    for (int i = 1; i < res.size(); i += 2)
        cout << ")";
    cout << endl;

    //cout << stateToStr(res[res.size() - 1]) << endl;
}

string changeState(string state, int indRow) {
    for (int i = 0; i < STATE_SIZE; i++)
        temp[i] = state[i];
    temp[IND[indRow][0]] = state[IND[indRow][4]];
    temp[IND[indRow][4]] = state[IND[indRow][0]];
    temp[IND[indRow][1]] = state[IND[indRow][3]];
    temp[IND[indRow][3]] = state[IND[indRow][1]];
    temp[IND[indRow][2]] = (temp[IND[indRow][2]] == '1') ? '0' : '1';

    return temp;
}

static void initIND() {
    for (int i = 0; i < indSize; i++) {
        IND[0][i] = (baseInd[i] + 0) % STATE_SIZE;
        IND[1][i] = (baseInd[i] + 3) % STATE_SIZE;
        IND[2][i] = (baseInd[i] + 6) % STATE_SIZE;
        IND[3][i] = (baseInd[i] + 9) % STATE_SIZE;
    }
}

string shuffleState(string state, int seed, int steps, bool show) {
    srand(seed);

    string temp = state;
    int op;

    if (show)
        cout << "Operators: ";
    for (int i = 0; i < steps; i++) {
        op = rand();
        op = op % OPERATOR_COUNT;
        if (show)
            if (i != steps - 1)
                cout << moves[op] << ", ";
            else cout << moves[op] << endl;
        temp = changeState(temp, op);
    }
    return temp;
}

string stateToStr(string state) {
    string temp(STATE_SIZE * 3 - 2, ' ');
    for (int i = 0; i < STATE_SIZE - 1; i++) {
        temp[i * 3] = state[i];
        temp[i * 3 + 1] = ',';
        temp[i * 3 + 2] = ' ';
    }
    temp[STATE_SIZE * 3 - 3] = state[STATE_SIZE - 1];
    return temp;
}

static void printStateSpace(ssType stateSpace) {
    auto iter_1 = stateSpace.begin();
    for (int i = 0; i < stateSpace.size(); i++) {
        cout << stateToStr(iter_1->first) << ":" << endl;
        auto iter_2 = iter_1->second.begin();
        for (int j = 0; j < iter_1->second.size(); j++) {
            cout << "  " << iter_2->first << " - " << stateToStr(iter_2->second) << endl;
            iter_2++;
        }
        iter_1++;
    }
}

static void printOperators() {
    for (int i = 0; i < OPERATOR_COUNT; i++)
        cout << moves[i] << "(" << stateToStr(G0) << ") = " << stateToStr(changeState(G0, i)) << endl;
}

bool isTarget(string state) {
    for (int i = 0; i < STATE_SIZE; i++)
        if (state[i] != G0[i])
            return false;
    return true;
}




static int h1(string state) {
    int res = 0;
    for (int i = 2; i < STATE_SIZE; i += 3)
        res += state[i] != G0[i];
    return res;
}

static int h2(string state) {
    int res = 0;
    for (int i = 0; i < STATE_SIZE; i += 3)
        res += !(state[i] == G0[i] && state[i + 1] == G0[i + 1]);
    return res;
}

static int h3(string state) {
    int res = 0;
    for (int i = 0; i < STATE_SIZE; i += 3) {
        res += state[i] != G0[i];
        res += state[i + 1] != G0[i + 1];
    }
    return res;
}


struct StateNode {
    int f = 10000;
    int g = 10000;
    string op;
    string state;
    string parent;

    bool operator<(StateNode const& other) const {
        if (f != other.f) return f < other.f;
        return state < other.state;
    }
    bool operator==(StateNode const& other) const {
        return state == other.state;
    }
};
struct StateNodeHash {
    size_t operator()(StateNode const& n) const noexcept {
        return std::hash<std::string>()(n.state);
    }
};

vector<string> A_search(ssType stateSpace, string from, string to, function<int(string)> h, bool show) {
    set<StateNode> open;
    open.insert(StateNode(h(from), 0, "", from, ""));
    unordered_set<StateNode, StateNodeHash> closed;
    StateNode current;
    string childStr;
    StateNode childNode;
    vector<pair<string, string>> children;

    int steps = 0;
    bool foundInSet;
    bool found = false;
    while (!open.empty()) {
        current = *open.begin();
        open.erase(open.begin());
        if (show) {
            cout << "Current state: " << stateToStr(current.state) << " | f = " << current.f << endl;
            cout << " It's children:" << endl;
        }

        if (current.state == to) {
            found = true;
            break;
        }
        closed.insert(current);

        children = stateSpace.at(current.state);
        for (int i = 0; i < children.size(); i++) {
            childStr = children[i].second;
            childNode = {
                h(childStr) + current.g,
                current.g + 1,
                children[i].first,
                childStr,
                current.state
            };
            if (show) {
                cout << " " << stateToStr(childStr) << " | f = " << childNode.f << endl;
            }

            foundInSet = false;

            auto itO = open.begin();
            for (int i = 0; i < open.size(); i++) {
                if (itO->state == childStr) {
                    if (itO->f > childNode.f) {
                        open.erase(itO);
                        open.insert(childNode);
                        foundInSet = true;
                        break;
                    }
                }
                itO++;
            }
            if (!foundInSet) {
                auto itC = closed.begin();
                for (int i = 0; i < closed.size(); i++) {
                    if (itC->state == childStr) {
                        if (itC->f > childNode.f) {
                            closed.erase(itC);
                            open.insert(childNode);
                            foundInSet = true;
                            break;
                        }
                    }
                    itC++;
                }
            }
            if (!foundInSet) {
                open.insert(childNode);
            }
        }
        steps++;
    }

    cout << "Steps taken: " << steps << endl << endl;
    if (!found) {
        return {};
    }
    else {
        vector<string> path;

        while (current.parent != "") {
            path.push_back(current.state);
            path.push_back(current.op);
            auto itC = closed.begin();
            for (int i = 0; i < closed.size(); i++) {
                if (itC->state == current.parent) {
                    current = *itC;
                    break;
                }
                itC++;
            }
        }
        path.push_back(current.state);
        reverse(path.begin(), path.end());

        return path;
    }
}
