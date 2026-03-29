#include "pch.h"
#include "CppUnitTest.h"
#include "../lab11_5/lab11_5.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestStructFileIntegrity)
		{
			const char* testFile = "integrity_test.dat";
			std::remove(testFile);

			DisciplineRecord dr = {};
			strcpy_s(dr.teacher.surname, "Ivanov");
			strcpy_s(dr.disciplineName, "Math");
			dr.studentCount = 2;
			dr.students[0].avgGrade = 4.5;
			dr.students[1].avgGrade = 2.5;

			std::ofstream fout(testFile, std::ios::binary);
			fout.write((char*)&dr, sizeof(DisciplineRecord));
			fout.close();

			DisciplineRecord readDr = {};
			std::ifstream fin(testFile, std::ios::binary);
			fin.read((char*)&readDr, sizeof(DisciplineRecord));
			fin.close();

			Assert::AreEqual(0, strcmp(dr.teacher.surname, readDr.teacher.surname));
			Assert::AreEqual(dr.studentCount, readDr.studentCount);
			Assert::AreEqual(dr.students[0].avgGrade, readDr.students[0].avgGrade);

			std::remove(testFile);
		}

		TEST_METHOD(TestRemoveLowGradesLogic)
		{
			const char* testFile = "grades_test.dat";
			std::remove(testFile);

			DisciplineRecord dr = {};
			strcpy_s(dr.disciplineName, "Physics");
			dr.studentCount = 3;

			strcpy_s(dr.students[0].surname, "GoodStudent");
			dr.students[0].avgGrade = 5.0;

			strcpy_s(dr.students[1].surname, "BadStudent1");
			dr.students[1].avgGrade = 2.0; 

			strcpy_s(dr.students[2].surname, "BadStudent2");
			dr.students[2].avgGrade = 1.5; 

			std::ofstream fout(testFile, std::ios::binary);
			fout.write((char*)&dr, sizeof(DisciplineRecord));
			fout.close();

			RemoveLowPerformingStudents(testFile);

			std::ifstream fin(testFile, std::ios::binary);
			DisciplineRecord resultDr;
			fin.read((char*)&resultDr, sizeof(DisciplineRecord));
			fin.close();

			Assert::AreEqual(1, resultDr.studentCount);
			Assert::AreEqual(0, strcmp(resultDr.students[0].surname, "GoodStudent"));

			std::remove(testFile);
		}
	};
}
