#include <iostream>
#include "Student.h"

using namespace std;

int main() {
    int N;
    cout << "Enter N: "; cin >> N;

    Student* p = new Student[N];

    Create(p, N);

    cout << "\n--- Index Sorted Table ---\n";
    int* I = IndexSort(p, N);
    PrintIndexSorted(p, I, N);

    delete[] I;


    cout << "\n--- Physically Sorted Table ---\n";
    Sort(p, N);
    Print(p, N); 

    cout << "\n--- Task 3: Binary Search ---\n";

    string searchSurname;
    int searchSpec;
    int searchGrade;

    cout << "Enter keys for search:" << endl;
    cout << " Surname: "; cin >> searchSurname;
    cout << " Speciality (0-4): "; cin >> searchSpec;
    cout << " Grade (Mark for 3th profile subject): "; cin >> searchGrade;

    int resultIndex = BinSearch(p, N, searchSurname, (Speciality)searchSpec, searchGrade);

    if (resultIndex != -1) {
        cout << "\n[+] Student found at index: " << resultIndex
            << " (Position in table: " << resultIndex + 1 << ")" << endl;

    }
    else {
        cout << "\n[-] Student not found." << endl;
    }

    delete[] p;
    return 0;
}