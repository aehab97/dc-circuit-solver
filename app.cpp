// DC Circuit Solver (Nodal Analysis) - for independent voltage and current sources, and resistors.
// Hope u've read the guide <3
#include <iostream>
#include <cmath>
using namespace std;

const int MAX_ELEMENTS = 50;
const int MAX_SIZE = 30;          // max number of unknowns

// ---- the circuit (parallel arrays: element number i has these 4 values) ----
char type[MAX_ELEMENTS];          // 'R', 'V' or 'I'
int nodeA[MAX_ELEMENTS];
int nodeB[MAX_ELEMENTS];
double value[MAX_ELEMENTS];
int numElements = 0;
int numNodes = 0;                
int numVSources = 0;

// unknowns x = [V1 ... Vn , current of 1st voltage source, current of 2nd and so on]
double M[MAX_SIZE][MAX_SIZE + 1]; //  +1 for last column, holds b
int numUnknowns = 0;                     // numNodes + numVSources

// Inputs the circuit from the user.
void readCircuit() {
    cout << "Number of nodes (without ground 0): ";
    cin >> numNodes;
    cout << "Enter elements (R/V/I a b value), 'end' to finish:\n";
    char t;
    while (cin >> t && t != 'e' && numElements < MAX_ELEMENTS) {
        int a, b;
        double v;
        cin >> a >> b >> v;
        if (t != 'R' && t != 'V' && t != 'I') {
            cout << "  unknown element type, ignored\n";
        } else if (a < 0 || b < 0 || a > numNodes || b > numNodes) {
            cout << "  invalid node number, ignored\n";
        } else if (t == 'R' && v == 0) {
            cout << "  resistor cannot be 0, ignored\n";
        } else {
            type[numElements] = t;
            nodeA[numElements] = a;
            nodeB[numElements] = b;
            value[numElements] = v;
            numElements++;
            if (t == 'V') numVSources++;
        }
    }
}

// Adds each element's contribution to the matrix 
// the most important part of the program ;)
void buildMatrix() {
    numUnknowns = numNodes + numVSources;
    for (int i = 0; i < numUnknowns; i++)
        for (int j = 0; j <= numUnknowns; j++)
            M[i][j] = 0;

    int vs = 0;                                
    for (int e = 0; e < numElements; e++) {
        int a = nodeA[e], b = nodeB[e];        
        if (type[e] == 'R') {
            double g = 1.0 / value[e];          
            if (a > 0) M[a-1][a-1] += g;
            if (b > 0) M[b-1][b-1] += g;
            if (a > 0 && b > 0) {
                M[a-1][b-1] -= g;
                M[b-1][a-1] -= g;
            }
        } else if (type[e] == 'I') {
            if (a > 0) M[a-1][numUnknowns] -= value[e]; //  leaves node a
            if (b > 0) M[b-1][numUnknowns] += value[e]; //  enters node b
        } else {                                 // 'V'
            int k = numNodes + vs;               // extra unknown for this source's current
            vs++;
            if (a > 0) { M[a-1][k] += 1; M[k][a-1] += 1; }
            if (b > 0) { M[b-1][k] -= 1; M[k][b-1] -= 1; }
            M[k][numUnknowns] = value[e];               // Va - Vb = value
        }
    }
}

void printMatrix() {
    cout << "\nEquations [A | b]:\n";
    for (int i = 0; i < numUnknowns; i++) {
        for (int j = 0; j < numUnknowns; j++) cout << M[i][j] << "\t";
        cout << "| " << M[i][numUnknowns] << "\n";
    }
}

// Gaussian elimination with partial pivoting.
bool solve() {
    for (int col = 0; col < numUnknowns; col++) {
        // 1) find the row with the biggest number in this column
        int best = col;
        for (int r = col + 1; r < numUnknowns; r++)
            if (fabs(M[r][col]) > fabs(M[best][col])) best = r;
        if (fabs(M[best][col]) < 1e-12) return false;   // singular
        // 2) swap it up
        for (int c = 0; c <= numUnknowns; c++) {
            double tmp = M[col][c];
            M[col][c] = M[best][c];
            M[best][c] = tmp;
        }
        // 3) make the numbers below the pivot zero
        for (int r = col + 1; r < numUnknowns; r++) {
            double f = M[r][col] / M[col][col];
            for (int c = col; c <= numUnknowns; c++) M[r][c] -= f * M[col][c];
        }
    }
    // back substitution: from the last equation to the first
    for (int i = numUnknowns - 1; i >= 0; i--) {
        double s = M[i][numUnknowns];
        for (int j = i + 1; j < numUnknowns; j++) s -= M[i][j] * M[j][numUnknowns];
        M[i][numUnknowns] = s / M[i][i];
    }
    return true;
}

void printResults() {
    cout << "\nNode voltages:\n";
    for (int i = 0; i < numNodes; i++)
        cout << "  V" << i + 1 << " = " << M[i][numUnknowns] << " V\n";
    cout << "Voltage source currents (into the + terminal):\n";
    for (int k = 0; k < numVSources; k++)
        cout << "  source " << k + 1 << " : " << M[numNodes + k][numUnknowns] << " A\n";
}

int main() {
    readCircuit();
    buildMatrix();
    printMatrix();
    if (solve())
        printResults();
    else
        cout << "\nError: circuit cannot be solved (floating node, short circuit or conflicting sources).\n";
    return 0;
}
