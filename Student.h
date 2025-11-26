#pragma once
#include <iostream>
#include <string>
#include <iomanip>

using namespace std;
enum Speciality { KN, INF, ME, FI, TN };

struct Student {
	string prizv;
	int kurs;
	Speciality spec;
	int gradePhys;
	int gradeMath;
	union {
		int gradeProg;
		int gradeNumMethods;
		int gradePedagogy;
	};
};

void Print(Student* p, const int N);
void Create(Student* p, const int N);
int CountMath(Student* p, const int N);
void PrintExcellent(Student* p, const int N);
int GetGrade(Student s);
void Sort(Student* p, const int N);
int BinSearch(Student* p, const int N, string prizv, Speciality spec, int grade);
int* IndexSort(Student* p, const int N);
void PrintIndexSorted(Student* p, int* I, const int N);