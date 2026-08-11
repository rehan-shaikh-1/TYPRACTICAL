// PROGRAM 1: Hamming Code (Generation, Error Simulation, Detection & Correction) - C++
#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int data[20], r, m, i, j, k, p;
    int hamming[20];

    cout << "Enter number of data bits: ";
    cin >> m;

    cout << "Enter the data bits (0/1) one by one:\n";
    for (i = 0; i < m; i++)
        cin >> data[i];

    /* find smallest r such that 2^r >= m+r+1 */
    for (r = 0; pow(2, r) < (m + r + 1); r++);

    int n = m + r; /* total transmitted bits */

    j = 0;
    for (i = 1; i <= n; i++) {
        if ((i & (i - 1)) == 0) /* i is a power of 2 -> parity slot */
            hamming[i] = -1;    /* placeholder */
        else {
            hamming[i] = data[j];
            j++;
        }
    }

    /* compute each parity bit using even parity */
    for (i = 0; i < r; i++) {
        p = (int) pow(2, i);
        int sum = 0;
        for (k = 1; k <= n; k++)
            if ((k & p) && hamming[k] != -1)
                sum += hamming[k];
        hamming[p] = sum % 2;
    }

    cout << "\nHamming code (transmitted): ";
    for (i = 1; i <= n; i++)
        cout << hamming[i] << " ";
    cout << endl;

    /* ---- simulate a transmission error ---- */
    int errPos;
    cout << "\nEnter bit position to flip (1-" << n << ") to simulate an error: ";
    cin >> errPos;
    hamming[errPos] ^= 1;

    cout << "Received code (with error): ";
    for (i = 1; i <= n; i++)
        cout << hamming[i] << " ";
    cout << endl;

    /* ---- receiver: recompute syndrome ---- */
    int correctPos = 0;
    for (i = 0; i < r; i++) {
        p = (int) pow(2, i);
        int sum = 0;
        for (k = 1; k <= n; k++)
            if (k & p)
                sum += hamming[k];
        if (sum % 2 != 0)
            correctPos += p;
    }

    if (correctPos == 0)
        cout << "\nNo error detected.\n";
    else {
        cout << "\nError detected at bit position " << correctPos << endl;
        hamming[correctPos] ^= 1;
        cout << "Corrected code: ";
        for (i = 1; i <= n; i++)
            cout << hamming[i] << " ";
        cout << endl;
    }

    return 0;
}