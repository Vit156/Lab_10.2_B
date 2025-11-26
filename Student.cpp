#include "Student.h"

void Create(Student* p, const int N)
{
    int spec;
    for (int i = 0; i < N; i++)
    {
        cout << "Student " << i + 1 << ":" << endl;
        cin.get();
        cin.sync();

        cout << " Surname: "; getline(cin, p[i].prizv);
        cout << " Kurs: "; cin >> p[i].kurs;
        cout << " Speciality (0 - KN, 1 - INF, 2 - ME, 3 - FI, 4 - TN): ";
        cin >> spec;
        p[i].spec = (Speciality)spec;
        cout << "Physics grade: ";
        cin >> p[i].gradePhys;

        cout << "Math grade: ";
        cin >> p[i].gradeMath;

        switch (p[i].spec) {
        case KN:
            cout << "Programming grade: ";
            cin >> p[i].gradeProg;
            break;
        case INF:
            cout << "Num. Methods grade: ";
            cin >> p[i].gradeNumMethods;
            break;
        default:
            cout << "Pedagogy grade: ";
            cin >> p[i].gradePedagogy;
            break;
        }
        cout << endl;
    }
}

void Print(Student* p, const int N)
{
    string specStr[] = { "KN", "INF", "ME", "FI", "TN" };

    cout << "=======================================================================================" << endl;
    cout << "| " << setw(3) << "No" << " | "
        << setw(10) << left << "Surname" << " | "
        << setw(4) << "Kurs" << " | "
        << setw(4) << "Spec" << " | "
        << setw(4) << "Phys" << " | "
        << setw(4) << "Math" << " | "
        << setw(4) << "Prog" << " | "
        << setw(4) << "NumM" << " | "
        << setw(4) << "Peda" << " |" << endl;
    cout << "---------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < N; i++)
    {

        cout << "| " << setw(3) << right << i + 1 << " | "
            << setw(10) << left << p[i].prizv << " | "
            << setw(4) << right << p[i].kurs << " | "
            << setw(4) << left << specStr[p[i].spec] << " | "
            << setw(4) << right << p[i].gradePhys << " | "
            << setw(4) << right << p[i].gradeMath << " | ";


        switch (p[i].spec) {
        case KN:
            cout << setw(4) << right << p[i].gradeProg << " | "
                << setw(4) << " " << " | "
                << setw(4) << " " << " |";
            break;
        case INF:
            cout << setw(4) << " " << " | "
                << setw(4) << right << p[i].gradeNumMethods << " | "
                << setw(4) << " " << " |";
            break;
        default:
            cout << setw(4) << " " << " | "
                << setw(4) << " " << " | "
                << setw(4) << right << p[i].gradePedagogy << " |";
            break;
        }
        cout << endl;
    }
    cout << "=======================================================================================" << endl;
}


int CountMath(Student* p, const int N) {
    int cnt5 = 0;
    int cnt4 = 0;
    int cnt3 = 0;

    for (int i = 0; i < N; i++) {
        if (p[i].gradeMath == 5) cnt5++;
        else if (p[i].gradeMath == 4) cnt4++;
        else if (p[i].gradeMath == 3) cnt3++;
    }

    cout << "Math 5: " << cnt5 << endl;
    cout << "Math 4: " << cnt4 << endl;
    cout << "Math 3: " << cnt3 << endl;

    return cnt5;
}

void PrintExcellent(Student* p, const int N) {
    cout << "Students, who have Excellent in Math and Physics:" << endl;
    cout << "--------------" << endl;

    bool found = false;

    for (int i = 0; i < N; i++)
    {
        if (p[i].gradeMath == 5 && p[i].gradePhys == 5) {
            cout << "| " << setw(10) << left << p[i].prizv << " |" << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Nobody have Excellent in Math and Physics." << endl;
    }
    cout << "--------------" << endl;

}

int GetGrade(Student s) {
    switch (s.spec) {
    case KN: return s.gradeProg;
    case INF: return s.gradeNumMethods;
    default: return s.gradePedagogy;
    }
}

void Sort(Student* p, const int N) {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - 1 - i; j++) {
            if (GetGrade(p[j]) > GetGrade(p[j + 1]) || 
                GetGrade(p[j]) == GetGrade(p[j + 1]) && p[j].spec > p[j + 1].spec || 
                GetGrade(p[j]) == GetGrade(p[j + 1]) && p[j].spec == p[j + 1].spec && p[j].prizv > p[j + 1].prizv)
            {
                Student temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

int BinSearch(Student* p, const int N, string prizv, Speciality spec, int grade)
{
    int L = 0, R = N - 1, m;

    while (L <= R)
    {
        m = (L + R) / 2;

        if (GetGrade(p[m]) == grade && p[m].spec == spec && p[m].prizv == prizv)
            return m; 

        if (GetGrade(p[m]) > grade ||
            (GetGrade(p[m]) == grade && p[m].spec > spec) ||
            (GetGrade(p[m]) == grade && p[m].spec == spec && p[m].prizv > prizv))
        {
            R = m - 1; 
        }
        else
        {
            L = m + 1; 
        }
    }

    return -1; 
}

int* IndexSort(Student* p, const int N)
{
    int* I = new int[N];
    for (int i = 0; i < N; i++)
        I[i] = i;


    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - 1 - i; j++) {

            if (GetGrade(p[I[j]]) > GetGrade(p[I[j + 1]]) ||
                (GetGrade(p[I[j]]) == GetGrade(p[I[j + 1]]) && p[I[j]].spec > p[I[j + 1]].spec) ||
                (GetGrade(p[I[j]]) == GetGrade(p[I[j + 1]]) && p[I[j]].spec == p[I[j + 1]].spec && p[I[j]].prizv > p[I[j + 1]].prizv))
            {
               
                int temp = I[j];
                I[j] = I[j + 1];
                I[j + 1] = temp;
            }
        }
    }
    return I;
}


void PrintIndexSorted(Student* p, int* I, const int N)
{
    string specStr[] = { "KN", "INF", "ME", "FI", "TN" };

    cout << "=======================================================================================" << endl;
    cout << "| " << setw(3) << "No" << " | "
        << setw(10) << left << "Surname" << " | "
        << setw(4) << "Kurs" << " | "
        << setw(4) << "Spec" << " | "
        << setw(4) << "Phys" << " | "
        << setw(4) << "Math" << " | "
        << setw(4) << "Prog" << " | "
        << setw(4) << "NumM" << " | "
        << setw(4) << "Peda" << " |" << endl;
    cout << "---------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < N; i++)
    {

        int idx = I[i]; 

        cout << "| " << setw(3) << right << i + 1 << " | "
            << setw(10) << left << p[idx].prizv << " | "
            << setw(4) << right << p[idx].kurs << " | "
            << setw(4) << left << specStr[p[idx].spec] << " | "
            << setw(4) << right << p[idx].gradePhys << " | "
            << setw(4) << right << p[idx].gradeMath << " | ";

        switch (p[idx].spec) {
        case KN:
            cout << setw(4) << right << p[idx].gradeProg << " | " << setw(4) << " " << " | " << setw(4) << " " << " |";
            break;
        case INF:
            cout << setw(4) << " " << " | " << setw(4) << right << p[idx].gradeNumMethods << " | " << setw(4) << " " << " |";
            break;
        default:
            cout << setw(4) << " " << " | " << setw(4) << " " << " | " << setw(4) << right << p[idx].gradePedagogy << " |";
            break;
        }
        cout << endl;
    }
    cout << "=======================================================================================" << endl;
}

  